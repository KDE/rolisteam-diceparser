// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <QHash>
#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>

#include <string>
#include <unordered_map>
#include <vector>

#include <diceparser/diceparser.h>
#include <diceparser/diceparserhelper.h>
#include <diceparser/highlightdice.h>

namespace py= pybind11;

// ============================================================================
// Qt -> Python conversion helpers
// ============================================================================

static QString toQString(const std::string& value)
{
    return QString::fromUtf8(value.c_str());
}

static std::string toStdString(const QString& value)
{
    return value.toUtf8().toStdString();
}

static std::vector<std::string> toStdVector(const QStringList& values)
{
    std::vector<std::string> result;
    result.reserve(values.size());

    for(const QString& value : values)
        result.emplace_back(toStdString(value));

    return result;
}

// ============================================================================
// Convert HighLightDice -> Python dict
// ============================================================================

static py::dict highLightDiceToPython(const HighLightDice& dice)
{
    py::dict result;
    auto resultVector= dice.result().toVector();
    result["result"]= py::cast(std::vector<qint64>(resultVector.begin(), resultVector.end()));

    result["highlighted"]= dice.isHighlighted();

    result["color"]= toStdString(dice.color());

    result["displayed"]= dice.displayed();

    result["faces"]= dice.faces();

    result["uuid"]= toStdString(dice.uuid());

    result["result_string"]= toStdString(dice.getResultString());

    return result;
}

// ============================================================================
// Convert ExportedDiceResult -> Python dict
//
// C++:
//
// QMap<
//     quint64,
//     QList<
//         QList<HighLightDice>
//     >
// >
//
// Python:
//
// dict[int, list[list[dict]]]
// ============================================================================

static py::dict exportedDiceResultToPython(const ExportedDiceResult& exported)
{
    py::dict result;

    for(auto it= exported.constBegin(); it != exported.constEnd(); ++it)
    {
        py::list instructionResults;

        const QList<ListDiceResult>& lists= it.value();

        for(const ListDiceResult& diceList : lists)
        {
            py::list diceResults;

            for(const HighLightDice& dice : diceList)
            {
                diceResults.append(highLightDiceToPython(dice));
            }

            instructionResults.append(diceResults);
        }

        result[py::int_(it.key())]= instructionResults;
    }

    return result;
}

// ============================================================================
// Python module
// ============================================================================

PYBIND11_MODULE(diceparser, m)
{
    m.doc()= "Python bindings for DiceParser";

    // ========================================================================
    // Enums
    // ========================================================================

    py::enum_<Dice::CONDITION_STATE>(m, "ConditionState")
        .value("ERROR_STATE", Dice::CONDITION_STATE::ERROR_STATE)
        .value("ALWAYSTRUE", Dice::CONDITION_STATE::ALWAYSTRUE)
        .value("UNREACHABLE", Dice::CONDITION_STATE::UNREACHABLE)
        .value("REACHABLE", Dice::CONDITION_STATE::REACHABLE)
        .export_values();

    py::enum_<Dice::ERROR_CODE>(m, "ErrorCode")
        .value("NO_DICE_ERROR", Dice::ERROR_CODE::NO_DICE_ERROR)
        .value("DIE_RESULT_EXPECTED", Dice::ERROR_CODE::DIE_RESULT_EXPECTED)
        .value("BAD_SYNTAXE", Dice::ERROR_CODE::BAD_SYNTAXE)
        .value("ENDLESS_LOOP_ERROR", Dice::ERROR_CODE::ENDLESS_LOOP_ERROR)
        .value("DIVIDE_BY_ZERO", Dice::ERROR_CODE::DIVIDE_BY_ZERO)
        .value("NOTHING_UNDERSTOOD", Dice::ERROR_CODE::NOTHING_UNDERSTOOD)
        .value("NO_DICE_TO_ROLL", Dice::ERROR_CODE::NO_DICE_TO_ROLL)
        .value("TOO_MANY_DICE", Dice::ERROR_CODE::TOO_MANY_DICE)
        .value("NO_VARIBALE", Dice::ERROR_CODE::NO_VARIBALE)
        .value("INVALID_INDEX", Dice::ERROR_CODE::INVALID_INDEX)
        .value("UNEXPECTED_CHARACTER", Dice::ERROR_CODE::UNEXPECTED_CHARACTER)
        .value("NO_PREVIOUS_ERROR", Dice::ERROR_CODE::NO_PREVIOUS_ERROR)
        .value("NO_VALID_RESULT", Dice::ERROR_CODE::NO_VALID_RESULT)
        .value("SCALAR_RESULT_EXPECTED", Dice::ERROR_CODE::SCALAR_RESULT_EXPECTED)
        .value("NO_VALIDATOR_LIST", Dice::ERROR_CODE::NO_VALIDATOR_LIST)
        .value("NO_INTERNAL_INSTRUCTION", Dice::ERROR_CODE::NO_INTERNAL_INSTRUCTION)
        .export_values();

    py::enum_<Dice::RESULT_TYPE>(m, "ResultType")
        .value("NONE", Dice::RESULT_TYPE::NONE)
        .value("SCALAR", Dice::RESULT_TYPE::SCALAR)
        .value("STRING", Dice::RESULT_TYPE::STRING)
        .value("DICE_LIST", Dice::RESULT_TYPE::DICE_LIST)
        .export_values();

    py::enum_<Dice::ConditionType>(m, "ConditionType")
        .value("OnEach", Dice::ConditionType::OnEach)
        .value("OnEachValue", Dice::ConditionType::OnEachValue)
        .value("OneOfThem", Dice::ConditionType::OneOfThem)
        .value("AllOfThem", Dice::ConditionType::AllOfThem)
        .value("OnScalar", Dice::ConditionType::OnScalar)
        .export_values();

    py::enum_<Dice::CompareOperator>(m, "CompareOperator")
        .value("Equal", Dice::CompareOperator::Equal)
        .value("GreaterThan", Dice::CompareOperator::GreaterThan)
        .value("LesserThan", Dice::CompareOperator::LesserThan)
        .value("GreaterOrEqual", Dice::CompareOperator::GreaterOrEqual)
        .value("LesserOrEqual", Dice::CompareOperator::LesserOrEqual)
        .value("Different", Dice::CompareOperator::Different)
        .export_values();

    py::enum_<Dice::ArithmeticOperator>(m, "ArithmeticOperator")
        .value("PLUS", Dice::ArithmeticOperator::PLUS)
        .value("MINUS", Dice::ArithmeticOperator::MINUS)
        .value("DIVIDE", Dice::ArithmeticOperator::DIVIDE)
        .value("MULTIPLICATION", Dice::ArithmeticOperator::MULTIPLICATION)
        .value("INTEGER_DIVIDE", Dice::ArithmeticOperator::INTEGER_DIVIDE)
        .value("POW", Dice::ArithmeticOperator::POW)
        .export_values();

    py::enum_<Dice::LogicOperation>(m, "LogicOperation")
        .value("OR", Dice::LogicOperation::OR)
        .value("EXCLUSIVE_OR", Dice::LogicOperation::EXCLUSIVE_OR)
        .value("AND", Dice::LogicOperation::AND)
        .value("NONE", Dice::LogicOperation::NONE)
        .export_values();

    py::enum_<Dice::ConditionOperator>(m, "ConditionOperator")
        .value("Modulo", Dice::ConditionOperator::Modulo)
        .export_values();

    // ========================================================================
    // HighLightDice
    // ========================================================================

    py::class_<HighLightDice>(m, "HighLightDice")
        .def(py::init<QList<qint64>, bool, QString, bool, quint64, const QString&>(), py::arg("result"),
             py::arg("highlighted"), py::arg("color"), py::arg("displayed"), py::arg("faces"), py::arg("uuid"))

        .def("result",
             [](const HighLightDice& self)
             {
                 const QList<qint64> values= self.result();

                 std::vector<std::int64_t> result;
                 result.reserve(values.size());

                 for(qint64 value : values)
                     result.push_back(static_cast<std::int64_t>(value));

                 return result;
             })

        .def(
            "set_result",
            [](HighLightDice& self, const std::vector<std::int64_t>& values)
            {
                QList<qint64> result;

                for(std::int64_t value : values)
                    result.append(static_cast<qint64>(value));

                self.setResult(result);
            },
            py::arg("result"))

        .def("is_highlighted", &HighLightDice::isHighlighted)

        .def("set_highlight", &HighLightDice::setHighlight, py::arg("highlighted"))

        .def("color", [](const HighLightDice& self) { return toStdString(self.color()); })

        .def(
            "set_color", [](HighLightDice& self, const std::string& color) { self.setColor(toQString(color)); },
            py::arg("color"))

        .def("displayed", &HighLightDice::displayed)

        .def("set_displayed", &HighLightDice::setDisplayed, py::arg("displayed"))

        .def("faces", &HighLightDice::faces)

        .def("set_faces", &HighLightDice::setFaces, py::arg("faces"))

        .def("result_string", [](const HighLightDice& self) { return toStdString(self.getResultString()); })

        .def("uuid", [](const HighLightDice& self) { return toStdString(self.uuid()); })

        .def(
            "set_uuid", [](HighLightDice& self, const std::string& uuid) { self.setUuid(toQString(uuid)); },
            py::arg("uuid"));

    // ========================================================================
    // DiceParser
    // ========================================================================

    py::class_<DiceParser>(m, "DiceParser")
        .def(py::init<>())

        // --------------------------------------------------------------------
        // Parsing
        // --------------------------------------------------------------------

        .def(
            "parse_line", [](DiceParser& self, const std::string& command, bool allow_alias)
            { return self.parseLine(toQString(command), allow_alias); }, py::arg("command"),
            py::arg("allow_alias")= true)

        .def("start", &DiceParser::start)

        // --------------------------------------------------------------------
        // Debug
        // --------------------------------------------------------------------

        .def(
            "write_down_dot_tree", [](DiceParser& self, const std::string& filepath)
            { self.writeDownDotTree(toQString(filepath)); }, py::arg("filepath"))

        // --------------------------------------------------------------------
        // Result checks
        // --------------------------------------------------------------------

        .def("has_integer_result_not_in_first", &DiceParser::hasIntegerResultNotInFirst)

        .def("has_dice_result", &DiceParser::hasDiceResult)

        .def("has_string_result", &DiceParser::hasStringResult)

        // --------------------------------------------------------------------
        // Aliases
        // --------------------------------------------------------------------

        .def("clean_aliases", &DiceParser::cleanAliases)

        .def(
            "convert_alias", [](const DiceParser& self, const std::string& command)
            { return toStdString(self.convertAlias(toQString(command))); }, py::arg("command"))

        // --------------------------------------------------------------------
        // Results
        // --------------------------------------------------------------------

        .def("all_first_result_as_string",
             [](DiceParser& self)
             {
                 bool hasAlias= false;

                 const QStringList values= self.stringResultFromEachInstruction(hasAlias);

                 return py::make_tuple(toStdVector(values), hasAlias);
             })

        .def("start_node_count", &DiceParser::startNodeCount)

        .def("scalar_results_from_each_instruction",
             [](const DiceParser& self)
             {
                 const QList<qreal> values= self.scalarResultsFromEachInstruction();

                 std::vector<double> result;
                 result.reserve(values.size());

                 for(qreal value : values)
                     result.push_back(static_cast<double>(value));

                 return result;
             })

        .def("string_result_from_each_instruction",
             [](const DiceParser& self)
             {
                 bool hasAlias= false;

                 const QStringList values= self.stringResultFromEachInstruction(hasAlias);

                 return py::make_tuple(toStdVector(values), hasAlias);
             })

        // --------------------------------------------------------------------
        // Dice results
        // --------------------------------------------------------------------

        .def("dice_result_from_each_instruction",
             [](const DiceParser& self)
             {
                 QList<ExportedDiceResult> results;

                 self.diceResultFromEachInstruction(results);

                 py::list pylist;
                 for(const auto &p : std::as_const(results))
                 {
                     auto re= exportedDiceResultToPython(p);
                     pylist.append(re);
                 }

                 return pylist;
             })

        // --------------------------------------------------------------------
        // Final result
        // --------------------------------------------------------------------

        .def("final_string_result",
             [](const DiceParser& self)
             {
                 auto colorize= [](const QString& text, const QString& color, bool highlighted)
                 {
                     Q_UNUSED(color);
                     Q_UNUSED(highlighted);

                     return text;
                 };

                 return toStdString(self.finalStringResult(colorize));
             })

        // --------------------------------------------------------------------
        // Information
        // --------------------------------------------------------------------

        .def("dice_command", [](const DiceParser& self) { return toStdString(self.diceCommand()); })

        .def("comment", [](const DiceParser& self) { return toStdString(self.comment()); })

        .def("human_readable_warning", [](const DiceParser& self) { return toStdString(self.humanReadableWarning()); })

        .def("human_readable_error", [](const DiceParser& self) { return toStdString(self.humanReadableError()); })

        // --------------------------------------------------------------------
        // JSON
        // --------------------------------------------------------------------

        .def(
            "result_as_json",
            [](const DiceParser& self, bool remove_unhighlighted)
            {
                auto colorize= [](const QString& text, const QString& color, bool highlighted)
                {
                    Q_UNUSED(color);
                    Q_UNUSED(highlighted);

                    return text;
                };

                return toStdString(self.resultAsJSon(colorize, remove_unhighlighted));
            },
            py::arg("remove_unhighlighted")= false)

        // --------------------------------------------------------------------
        // Configuration
        // --------------------------------------------------------------------

        .def(
            "set_path_to_help", [](DiceParser& self, const std::string& path) { self.setPathToHelp(toQString(path)); },
            py::arg("path"))

        .def(
            "set_variable_dictionary",
            [](DiceParser& self, const std::unordered_map<std::string, std::string>& variables)
            {
                QHash<QString, QString> qtVariables;

                for(const auto& entry : variables)
                {
                    qtVariables.insert(toQString(entry.first), toQString(entry.second));
                }

                self.setVariableDictionary(qtVariables);
            },
            py::arg("variables"))

        .def(
            "set_comment", [](DiceParser& self, const std::string& comment) { self.setComment(toQString(comment)); },
            py::arg("comment"));
}
