#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "generics/console_app.hpp"

namespace generics {
namespace {

std::string Session(const std::string& commands) {
    std::istringstream input(commands);
    std::ostringstream output;
    EXPECT_EQ(ConsoleApp{}.Run(input, output), 0);
    return output.str();
}

TEST(Console, SortsNumbersAndStudentsAndStopsOnExit) {
    auto output = Session("\nhelp\nshell 3 -5 1\nradix 257 1 257 -1\n"
                          "students radix Mia 9 Jo 6 Ann 9\nstudents shell Tim 5 Li 3\nexit\nshow\n");
    EXPECT_NE(output.find("Lab 4", 1), std::string::npos);
    EXPECT_NE(output.find("Sorted: -5 1 3\nSorted: -1 1 257 257\n"), std::string::npos);
    EXPECT_NE(output.find("Jo 6\nMia 9\nAnn 9\nLi 3\nTim 5\n"), std::string::npos);
    EXPECT_EQ(output.find("Counts:"), std::string::npos);
}

TEST(Console, InspectsAndEditsGraph) {
    auto output = Session("add-vertex B\nadd-vertex A\nadd-vertex C\nadd-edge B A\nadd-edge C B\n"
                          "vertex B\nedge B A\nreverse\nremove-edge A B\nremove-vertex C\nshow\nclear\nshow\n");
    EXPECT_NE(output.find("Vertex degree: 2\nNeighbors: A C\nIncident edges: (A, B) (B, C)"), std::string::npos);
    EXPECT_NE(output.find("Edge degree: 1"), std::string::npos);
    EXPECT_NE(output.find("Vertices: C B A\nEdges: (B, C) (A, B)"), std::string::npos);
    EXPECT_NE(output.find("Counts: 2 vertices, 0 edges"), std::string::npos);
    EXPECT_NE(output.find("Counts: 0 vertices, 0 edges"), std::string::npos);
    EXPECT_EQ(output.find("Error:"), std::string::npos);
}

TEST(Console, RecoversAfterInvalidInputAndPreservesState) {
    auto output = Session("add-vertex A\nadd-edge A B\nadd-edge A\nremove-vertex A extra\n"
                          "vertex B\nedge A B\nradix 9x\nshell\nstudents radix Bob\nstudents nope Jo 4\nshow\n");
    EXPECT_NE(output.find("Error: Vertex does not exist"), std::string::npos);
    EXPECT_NE(output.find("Error: Unknown command"), std::string::npos);
    EXPECT_NE(output.find("Vertex not found\nEdge not found"), std::string::npos);
    EXPECT_NE(output.find("Error: Invalid integer: 9x"), std::string::npos);
    EXPECT_NE(output.find("Error: Provide integers"), std::string::npos);
    EXPECT_NE(output.find("Error: Expected students"), std::string::npos);
    EXPECT_NE(output.find("Error: Choose shell or radix"), std::string::npos);
    EXPECT_NE(output.find("Vertices: A\nEdges:\nCounts: 1 vertices, 0 edges"), std::string::npos);
}

}  // namespace
}  // namespace generics
