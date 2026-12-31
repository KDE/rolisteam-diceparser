set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-permissive -pedantic -Wall")
set(CMAKE_AUTOMOC ON)
find_package(Qt6 ${QT_REQUIRED_VERSION} CONFIG REQUIRED COMPONENTS Core Gui Svg Test)

set(test_source testnode.cpp tst_dice.cpp)
add_executable(test_dice ${test_source})

target_link_libraries(test_dice PUBLIC Qt6::Core Qt6::Gui Qt6::Test PRIVATE diceparser_shared)
target_include_directories(test_dice PRIVATE ../../libparser/include ../../libparser/ ../../libparser/node ../../libparser/result)
add_test(NAME tst_diceparser COMMAND test_dice)

# Coverage-focused suite: exercises code paths the main suite does not reach.
add_executable(test_coverage tst_coverage.cpp)
target_link_libraries(test_coverage PUBLIC Qt6::Core Qt6::Gui Qt6::Test PRIVATE diceparser_shared)
target_include_directories(test_coverage PRIVATE ../../libparser/include ../../libparser/ ../../libparser/node ../../libparser/result)
# The deduplicated Discord command corpus, used by discordCorpusTest. The full
# file (~426k commands) is opt-in via DICE_CORPUS_FILE; by default the test
# runs the first 10,000 commands of this file.
target_compile_definitions(test_coverage PRIVATE DICE_CORPUS_FILE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/discord_commands.txt")
# DiceRoller lives in the QML-facing library, built only when QtQml is available.
if(TARGET diceparser_qobject)
    target_link_libraries(test_coverage PRIVATE diceparser_qobject)
    target_compile_definitions(test_coverage PRIVATE HAVE_DICEPARSER_QOBJECT)
endif()
add_test(NAME tst_coverage COMMAND test_coverage)

# Card deck suite: the decks:: operations and the card commands (C/z/w/q/v).
add_executable(test_cards tst_cards.cpp)
target_link_libraries(test_cards PUBLIC Qt6::Core Qt6::Gui Qt6::Test PRIVATE diceparser_shared)
target_include_directories(test_cards PRIVATE ../../libparser/include ../../libparser/ ../../libparser/node ../../libparser/result)
add_test(NAME tst_cards COMMAND test_cards)

# Standalone benchmark (speed / memory / randomness). Branch agnostic: it
# compiles against both the Qt and the standard C++ library.
set(bench_source dice_benchmark.cpp)
add_executable(dice_benchmark ${bench_source})
target_link_libraries(dice_benchmark PRIVATE diceparser_shared)
target_include_directories(dice_benchmark PRIVATE ../../libparser/include)
