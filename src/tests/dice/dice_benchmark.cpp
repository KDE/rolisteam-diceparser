/***************************************************************************
 * Copyright (C) 2024 by Renaud Guezennec
 * https://rolisteam.org/contact
 *
 *  This file is part of DiceParser
 *
 * DiceParser is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the
 * Free Software Foundation, Inc.,
 * 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 ***************************************************************************/
/**
 * @file dice_benchmark.cpp
 * @brief Standalone benchmark for the diceparser library.
 *
 * It measures three dimensions:
 *   - SPEED:       wall-clock time to parse + roll a set of commands
 *   - MEMORY:      resident set size growth under a parsing workload
 *   - RANDOMNESS:  chi-square goodness-of-fit of a single die vs. uniform
 *
 * The file is intentionally branch agnostic: it compiles unchanged against
 * both the Qt based library (master) and the standard C++ library
 * (stdrework). Two techniques make that possible:
 *   - Commands are passed as `const char*`, which converts implicitly to
 *     both `std::string` (stdrework) and `QString` (master).
 *   - Results are consumed through `auto` + range-based iteration, which
 *     works for both `std::vector<double>` and `QList<qreal>`.
 *
 * Output is emitted as `KEY=VALUE` lines grouped under section headers so it
 * can be parsed mechanically into a comparison report.
 */
#include <diceparser/diceparser.h>

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <type_traits>
#include <vector>

// sys/resource.h (getrusage) is Unix-only; on Windows the memory helpers
// below report -1 ("unavailable") instead.
#if !defined(_WIN32)
#include <sys/resource.h>
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace
{
    // -------------------------------------------------------------------------
    // Build flavour detection (labels the report; no Qt header is required).
    // On stdrework DiceParser::parseLine takes a std::string, so the expression
    // is well formed; on master it takes a QString (no implicit conversion from
    // std::string) and SFINAE discards the specialization.
    // -------------------------------------------------------------------------
    template <typename T, typename = void>
    struct parser_takes_std_string : std::false_type
    {
    };
    template <typename T>
    struct parser_takes_std_string<
        T, std::void_t<decltype(std::declval<T&>().parseLine(std::string{}))>> : std::true_type
    {
    };
    const char* buildFlavour()
    {
        return parser_takes_std_string<DiceParser>::value ? "std" : "qt";
    }

    // -------------------------------------------------------------------------
    // Memory helpers (Linux / macOS). On Windows they report -1, which the
    // report consumers treat as "unavailable" (the /proc based helpers below
    // already degrade the same way).
    // -------------------------------------------------------------------------
    long peakRssKb()
    {
#if defined(_WIN32)
        return -1; // getrusage() is Unix-only.
#else
        struct rusage usage;
        if(getrusage(RUSAGE_SELF, &usage) != 0)
            return -1;
        return usage.ru_maxrss; // KB on Linux and macOS
#endif
    }
    long currentRssKb()
    {
        FILE* f= fopen("/proc/self/status", "r");
        if(!f)
            return -1;
        char line[256];
        long val= -1;
        while(fgets(line, sizeof(line), f) != nullptr)
        {
            if(strncmp(line, "VmRSS:", 6) == 0)
            {
                val= strtol(line + 6, nullptr, 10);
                break;
            }
        }
        fclose(f);
        return val;
    }
    std::string cpuModel()
    {
        FILE* f= fopen("/proc/cpuinfo", "r");
        if(!f)
            return "unknown";
        char line[512];
        std::string model= "unknown";
        while(fgets(line, sizeof(line), f) != nullptr)
        {
            if(strncmp(line, "model name", 10) == 0)
            {
                char* colon= strchr(line, ':');
                if(colon)
                {
                    ++colon;
                    while(*colon == ' ')
                        ++colon;
                    char* end= colon + strlen(colon) - 1;
                    while(end > colon && (*end == '\n' || *end == '\r' || *end == ' '))
                        *end--= '\0';
                    model= colon;
                }
                break;
            }
        }
        fclose(f);
        return model;
    }

    // -------------------------------------------------------------------------
    // Chi-square p-value (regularized upper incomplete gamma, Numerical Recipes).
    // -------------------------------------------------------------------------
    double logGamma(double x)
    {
        static const double c[8]= {
            676.5203681218851, -1259.1392167224028, 771.32342877765313,
            -176.61502916214059, 12.507343278686905, -0.13857109526572012,
            9.9843695780195716e-6, 1.5056327351493116e-7
        };
        if(x < 0.5)
            return std::log(M_PI / std::sin(M_PI * x)) - logGamma(1.0 - x);
        x-= 1.0;
        double a= 0.99999999999980993;
        double t= x + 7.5;
        for(int i= 0; i < 8; ++i)
            a+= c[i] / (x + i + 1.0);
        return 0.5 * std::log(2.0 * M_PI) + (x + 0.5) * std::log(t) - t + std::log(a);
    }
    double gammaPseries(double a, double x)
    {
        double sum= 1.0 / a;
        double term= sum;
        for(int n= 1; n < 300; ++n)
        {
            term*= x / (a + n);
            sum+= term;
            if(std::fabs(term) < std::fabs(sum) * 1e-13)
                break;
        }
        return sum * std::exp(-x + a * std::log(x) - logGamma(a));
    }
    double gammaQcf(double a, double x)
    {
        const double tiny= 1e-30;
        double b= x + 1.0 - a;
        double c= 1.0 / tiny;
        double d= 1.0 / b;
        double h= d;
        for(int i= 1; i < 300; ++i)
        {
            double an= -i * (i - a);
            b+= 2.0;
            d= an * d + b;
            if(std::fabs(d) < tiny)
                d= tiny;
            c= b + an / c;
            if(std::fabs(c) < tiny)
                c= tiny;
            d= 1.0 / d;
            double del= d * c;
            h*= del;
            if(std::fabs(del - 1.0) < 1e-13)
                break;
        }
        return std::exp(-x + a * std::log(x) - logGamma(a)) * h;
    }
    double gammaQ(double a, double x)
    {
        if(x < 0.0 || a <= 0.0)
            return -1.0;
        if(x == 0.0)
            return 1.0;
        if(x < a + 1.0)
            return 1.0 - gammaPseries(a, x);
        return gammaQcf(a, x);
    }
    double chiSquarePValue(double chi2, int df)
    {
        return gammaQ(df / 2.0, chi2 / 2.0);
    }

    // -------------------------------------------------------------------------
    // Type agnostic result helpers (work for std::vector<double> and QList<qreal>).
    // -------------------------------------------------------------------------
    template <typename Container>
    double firstValue(const Container& c)
    {
        for(const auto& v : c)
            return static_cast<double>(v);
        return 0.0;
    }
    template <typename Container>
    double sumValues(const Container& c)
    {
        double s= 0.0;
        for(const auto& v : c)
            s+= static_cast<double>(v);
        return s;
    }

    // One full "roll a command" cycle: construct, parse, execute, read result.
    double rollOnce(const char* cmd)
    {
        DiceParser parser;
        parser.parseLine(cmd);
        parser.start();
        auto results= parser.scalarResultsFromEachInstruction();
        return sumValues(results);
    }
} // namespace

int main(int argc, char** argv)
{
    const int speedIters= (argc > 1) ? atoi(argv[1]) : 200000;
    const int randomRolls= (argc > 2) ? atoi(argv[2]) : 1000000;
    const int memIters= (argc > 3) ? atoi(argv[3]) : 100000;

    printf("DICE_BENCHMARK\n");
    printf("BUILD=%s\n", buildFlavour());
    printf("CPU=%s\n", cpuModel().c_str());
    printf("SPEED_ITERS=%d\n", speedIters);
    printf("RANDOM_ROLLS=%d\n", randomRolls);
    printf("MEMORY_ITERS=%d\n", memIters);

    // -------------------------------------------------------------------------
    // SPEED
    // -------------------------------------------------------------------------
    const char* commands[]= {
        "1d6", "2d6", "3d6+2", "1d100", "5d10", "1d20", "[10]a10", "2d6+1d8"
    };
    const int nCommands= static_cast<int>(sizeof(commands) / sizeof(commands[0]));

    printf("SPEED\n");
    double totalSink= 0.0;
    for(int c= 0; c < nCommands; ++c)
    {
        const char* cmd= commands[c];

        // Warm up (populate caches / allocator, stabilize timing).
        for(int i= 0; i < 1000; ++i)
            totalSink+= rollOnce(cmd);

        auto t0= std::chrono::steady_clock::now();
        for(int i= 0; i < speedIters; ++i)
            totalSink+= rollOnce(cmd);
        auto t1= std::chrono::steady_clock::now();

        double ms= std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count() / 1e6;
        double usPerOp= ms * 1000.0 / speedIters;
        printf("  CMD=%s TOTAL_MS=%.3f US_PER_OP=%.4f\n", cmd, ms, usPerOp);
    }

    // -------------------------------------------------------------------------
    // MEMORY
    // -------------------------------------------------------------------------
    printf("MEMORY\n");
    long baseRss= currentRssKb();
    for(int i= 0; i < memIters; ++i)
        totalSink+= rollOnce(commands[i % nCommands]);
    long afterRss= currentRssKb();
    long peakRss= peakRssKb();
    printf("  BASELINE_RSS_KB=%ld\n", baseRss);
    printf("  AFTER_RSS_KB=%ld\n", afterRss);
    printf("  PEAK_RSS_KB=%ld\n", peakRss);
    printf("  DELTA_RSS_KB=%ld\n", afterRss - baseRss);

    // -------------------------------------------------------------------------
    // RANDOMNESS: roll a single d6 and test against a uniform distribution.
    // -------------------------------------------------------------------------
    const int faces= 6;
    std::vector<long> freq(faces + 1, 0);
    double sum= 0.0;
    double sumSq= 0.0;
    for(int i= 0; i < randomRolls; ++i)
    {
        DiceParser parser;
        parser.parseLine("1d6");
        parser.start();
        auto results= parser.scalarResultsFromEachInstruction();
        double v= firstValue(results);
        int face= static_cast<int>(v);
        if(face >= 1 && face <= faces)
            freq[face]++;
        sum+= v;
        sumSq+= v * v;
    }
    double mean= sum / randomRolls;
    double variance= sumSq / randomRolls - mean * mean;
    if(variance < 0.0)
        variance= 0.0;
    double stddev= std::sqrt(variance);
    double expected= static_cast<double>(randomRolls) / faces;
    double chi2= 0.0;
    for(int f= 1; f <= faces; ++f)
    {
        double diff= freq[f] - expected;
        chi2+= diff * diff / expected;
    }
    double pValue= chiSquarePValue(chi2, faces - 1);

    printf("RANDOMNESS\n");
    printf("  DIE=d6 ROLLS=%d\n", randomRolls);
    printf("  MEAN=%.5f EXPECTED_MEAN=3.50000\n", mean);
    printf("  STDDEV=%.5f EXPECTED_STDDEV=1.70783\n", stddev);
    printf("  CHI2=%.4f DF=%d P_VALUE=%.6f\n", chi2, faces - 1, pValue);
    printf("  UNIFORMITY_PASS=%s\n", (pValue > 0.01) ? "yes" : "no");
    for(int f= 1; f <= faces; ++f)
        printf("  FREQ_%d=%ld\n", f, freq[f]);

    // Prevent the optimizer from removing the measured work.
    printf("SINK=%.3f\n", totalSink);
    return 0;
}
