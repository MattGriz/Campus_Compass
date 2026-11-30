// #include <catch2/catch_test_macros.hpp>
// #include <iostream>
// #include <sstream>
// #include "CampusCompass.h"
// using namespace std;



// // the syntax for defining a test is below. It is important for the name to be
// // unique, but you can group multiple tests with [tags]. A test can have
// // [multiple][tags] using that syntax.



// TEST_CASE("Invalid commands", "[invalid]") {
//     CampusCompass compass;
//     REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));

//     //invalid student name
//     REQUIRE_FALSE(compass.ParseCommand(
//         "insert \"A11y\" 45679999 1 1 COP3530"));

//     //invalid UFID
//     REQUIRE_FALSE(compass.ParseCommand(
//         "insert \"Alice\" 1234567 1 1 COP3530"));

//     //invalid class code format
//     REQUIRE_FALSE(compass.ParseCommand(
//         "insert \"Alice\" 12345678 1 1 cop3530"));

//     //invalid number of classes
//     REQUIRE_FALSE(compass.ParseCommand(
//         "insert \"Alice\" 12345678 1 0"));

//     //incorrect number of class arguments
//     REQUIRE_FALSE(compass.ParseCommand(
//         "insert \"Alice\" 12345678 1 2 COP3530"));

//     //misspelled command
//     REQUIRE_FALSE(compass.ParseCommand(
//         "remve 12345678"));

//     //extra arguments
//     REQUIRE_FALSE(compass.ParseCommand(
//         "isConnected 1 2 3"));
// }


// TEST_CASE("Edge cases", "[edgeCases]") {
//     CampusCompass compass;
//     REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));

//     //removing a student that does not exist
//     REQUIRE_FALSE(compass.ParseCommand(
//         "remove 12345678"));

//     //insert a valid student
//     REQUIRE(compass.ParseCommand(
//         "insert \"Alice\" 12345678 1 1 COP3530"));

//     //duplicate UFID
//     REQUIRE_FALSE(compass.ParseCommand(
//         "insert \"Bob\" 12345678 2 1 MAC2311"));

//     //dropping a class the student does not have
//     REQUIRE_FALSE(compass.ParseCommand(
//         "dropClass 12345678 MAC2311"));

//     //replacing a class with itself
//     REQUIRE_FALSE(compass.ParseCommand(
//         "replaceClass 12345678 COP3530 COP3530"));

//     //same starting and ending location
//     REQUIRE(compass.ParseCommand(
//         "isConnected 1 1"));

//     //nonexistent location
//     REQUIRE_FALSE(compass.ParseCommand(
//         "isConnected 1 99999"));

//     //dropping the student's final class
//     REQUIRE(compass.ParseCommand(
//         "dropClass 12345678 COP3530"));

//     //student should no longer exist
//     REQUIRE_FALSE(compass.ParseCommand(
//         "remove 12345678"));
// }


// TEST_CASE("Student management commands", "[students]") {
//     CampusCompass compass;
//     REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));

//     //insert two students
//     REQUIRE(compass.ParseCommand(
//         "insert \"Alice\" 12345678 1 2 COP3530 MAC2311"));

//     REQUIRE(compass.ParseCommand(
//         "insert \"Bob\" 87654321 2 1 CDA3101"));

//     //test replaceClass
//     REQUIRE(compass.ParseCommand(
//         "replaceClass 12345678 COP3530 CDA3101"));

//     REQUIRE_FALSE(compass.ParseCommand(
//         "dropClass 12345678 COP3530"));

//     //test dropClass
//     REQUIRE(compass.ParseCommand(
//         "dropClass 12345678 MAC2311"));

//     REQUIRE_FALSE(compass.ParseCommand(
//         "dropClass 12345678 MAC2311"));

//     //test removeClass
//     REQUIRE(compass.ParseCommand(
//         "removeClass CDA3101"));

//     //both students should have been removed
//     REQUIRE_FALSE(compass.ParseCommand("remove 12345678"));
//     REQUIRE_FALSE(compass.ParseCommand("remove 87654321"));

//     //test remove
//     REQUIRE(compass.ParseCommand(
//         "insert \"Charlie\" 11112222 1 1 COP3530"));

//     REQUIRE(compass.ParseCommand("remove 11112222"));
//     REQUIRE_FALSE(compass.ParseCommand("remove 11112222"));
// }


// TEST_CASE("Shortest paths after edge closure", "[shortestPath]") {
//     CampusCompass compass;
//     REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));

//     //insert student at location 49 with class at location 56
//     REQUIRE(compass.ParseCommand(
//         "insert \"Alice\" 12345678 49 1 PHY2048"));

//     //capture output
//     stringstream output;
//     streambuf* original = cout.rdbuf(output.rdbuf());

//     bool result = compass.ParseCommand(
//         "printShortestEdges 12345678");

//     //restore cout
//     cout.rdbuf(original);

//     //check output before closure
//     REQUIRE(result);
//     REQUIRE(output.str() ==
//         "Time For Shortest Edges: Alice\nPHY2048: 1\n");

//     //close connecting edge
//     REQUIRE(compass.ParseCommand(
//         "toggleEdgesClosure 1 49 56"));

//     //verify locations are disconnected
//     REQUIRE_FALSE(compass.ParseCommand("isConnected 49 56"));

//     //clear previous output
//     output.str("");
//     output.clear();

//     //capture new output
//     original = cout.rdbuf(output.rdbuf());

//     result = compass.ParseCommand(
//         "printShortestEdges 12345678");

//     cout.rdbuf(original);

//     //check output after closure
//     REQUIRE(result);
//     REQUIRE(output.str() ==
//         "Time For Shortest Edges: Alice\nPHY2048: -1\n");
// }
// // Refer to Canvas for a list of required tests. 
// // We encourage you to write more than required to ensure proper functionality, but only the ones on Canvas will be graded.

// // See the following for an example of how to easily test your output.
// // Note that while this works, I recommend also creating plenty of unit tests for particular functions within your code.
// // This pattern should only be used for final, end-to-end testing.

// // This uses C++ "raw strings" and assumes your CampusCompass outputs a string with
// //   the same thing you print.



// // TEST_CASE("Example CampusCompass Output Test", "[flag]") {
// //   // the following is a "raw string" - you can write the exact input (without
// //   //   any indentation!) and it should work as expected
// //   // this is based on the input and output of the first public test case
// //   string input = R"(6
// // insert "Student A" 10000001 1 1 COP3502
// // insert "Student B" 10000002 1 1 COP3502
// // insert "Student C" 10000003 1 2 COP3502 MAC2311
// // dropClass 10000001 COP3502
// // remove 10000001
// // removeClass COP3502
// // )";

// //   string expectedOutput = R"(successful
// // successful
// // successful
// // successful
// // unsuccessful
// // 2
// // )";

// //   string actualOutput;

// //   // somehow pass your input into your CampusCompass and parse it to call the
// //   // correct functions, for example:
// //   /*
// //   CampusCompass c;
// //   c.parseInput(input)
// //   // this would be some function that sends the output from your class into a string for use in testing
// //   actualOutput = c.getStringRepresentation()
// //   */

// //   REQUIRE(actualOutput == expectedOutput);
// // }
