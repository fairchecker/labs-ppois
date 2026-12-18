#include "generics/console_app.hpp"

#include <charconv>
#include <istream>
#include <iterator>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "generics/graph.hpp"
#include "generics/radix_sort.hpp"
#include "generics/shell_sort.hpp"
#include "generics/student.hpp"

namespace generics {
namespace {

using Network = Graph<std::string>;
using Tokens = std::vector<std::string>;

constexpr char kMenu[] =
    "Lab 4 | Variant 7\n"
    "  shell N ... | radix N ...             sort integers\n"
    "  students shell|radix NAME SCORE ...   sort students by score\n"
    "  add-vertex V | remove-vertex V        edit vertices\n"
    "  add-edge U V | remove-edge U V        edit edges\n"
    "  vertex V | edge U V                   inspect membership and degree\n"
    "  show | reverse | clear                inspect or reset graph\n"
    "  help | exit\n";

int ParseInt(const std::string& token) {
    int value = 0;
    const auto* end = token.data() + token.size();
    auto result = std::from_chars(token.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end) {
        throw std::invalid_argument("Invalid integer: " + token);
    }
    return value;
}

void SortNumbers(const Tokens& words, std::ostream& output) {
    if (words.size() == 1) {
        throw std::invalid_argument("Provide integers to sort");
    }
    std::vector<int> numbers;
    for (auto item = words.begin() + 1; item != words.end(); ++item) {
        numbers.push_back(ParseInt(*item));
    }
    if (words.front() == "shell") {
        ShellSort(numbers);
    } else {
        RadixSort(numbers);
    }
    output << "Sorted:";
    for (int number : numbers) {
        output << ' ' << number;
    }
    output << '\n';
}

void SortStudents(const Tokens& words, std::ostream& output) {
    constexpr std::size_t firstRecord = 2;
    constexpr std::size_t fields = 2;
    if (words.size() < firstRecord + fields || (words.size() - firstRecord) % fields != 0) {
        throw std::invalid_argument("Expected students shell|radix NAME SCORE ...");
    }
    std::vector<Student> group;
    for (auto index = firstRecord; index < words.size(); index += fields) {
        group.push_back({words[index], ParseInt(words[index + 1])});
    }
    if (words[1] == "radix") {
        RadixSort(group, &Student::score);
    } else if (words[1] == "shell") {
        ShellSort(group, [](const Student& left, const Student& right) { return left.score < right.score; });
    } else {
        throw std::invalid_argument("Choose shell or radix");
    }
    for (const auto& student : group) {
        output << student.name << ' ' << student.score << '\n';
    }
}

void InspectVertex(const Network& graph, const std::string& vertex, std::ostream& output) {
    if (!graph.HasVertex(vertex)) {
        output << "Vertex not found\n";
        return;
    }
    output << "Vertex degree: " << graph.VertexDegree(vertex) << "\nNeighbors:";
    for (const auto& neighbor : graph.Neighbors(vertex)) {
        output << ' ' << neighbor;
    }
    output << "\nIncident edges:";
    for (const auto& edge : graph.IncidentEdges(vertex)) {
        output << " (" << edge.first << ", " << edge.second << ')';
    }
    output << '\n';
}

void PrintReverse(const Network& graph, std::ostream& output) {
    output << "Vertices:";
    for (auto vertex = graph.rbegin(); vertex != graph.rend(); ++vertex) {
        output << ' ' << *vertex;
    }
    auto edges = graph.Edges();
    output << "\nEdges:";
    for (auto edge = edges.rbegin(); edge != edges.rend(); ++edge) {
        output << " (" << edge->first << ", " << edge->second << ')';
    }
    output << '\n';
}

void InspectGraph(const Tokens& words, const Network& graph, std::ostream& output) {
    const auto& command = words.front();
    if (command == "show" && words.size() == 1) {
        output << graph << "\nCounts: " << graph.VertexCount() << " vertices, " << graph.EdgeCount() << " edges\n";
    } else if (command == "reverse" && words.size() == 1) {
        PrintReverse(graph, output);
    } else if (command == "vertex" && words.size() == 2) {
        InspectVertex(graph, words[1], output);
    } else if (command == "edge" && words.size() == 3) {
        if (graph.HasEdge(words[1], words[2])) {
            output << "Edge degree: " << graph.EdgeDegree(words[1], words[2]) << '\n';
        } else {
            output << "Edge not found\n";
        }
    } else {
        throw std::invalid_argument("Unknown command or wrong argument count. Type help");
    }
}

void GraphCommand(const Tokens& words, Network& graph, std::ostream& output) {
    const auto& command = words.front();
    if (command == "add-vertex" && words.size() == 2) {
        graph.AddVertex(words[1]);
    } else if (command == "remove-vertex" && words.size() == 2) {
        graph.RemoveVertex(words[1]);
    } else if (command == "add-edge" && words.size() == 3) {
        graph.AddEdge(words[1], words[2]);
    } else if (command == "remove-edge" && words.size() == 3) {
        graph.RemoveEdge(words[1], words[2]);
    } else if (command == "clear" && words.size() == 1) {
        graph.clear();
    } else {
        return InspectGraph(words, graph, output);
    }
    output << "OK\n";
}

void Execute(const Tokens& words, Network& graph, std::ostream& output) {
    const auto& command = words.front();
    if (command == "help" && words.size() == 1) {
        output << kMenu;
    } else if (command == "shell" || command == "radix") {
        SortNumbers(words, output);
    } else if (command == "students") {
        SortStudents(words, output);
    } else {
        GraphCommand(words, graph, output);
    }
}

}  // namespace

int ConsoleApp::Run(std::istream& input, std::ostream& output) const {
    Network graph;
    std::string line;
    output << kMenu;
    while (std::getline(input, line)) {
        std::istringstream stream(line);
        Tokens words{std::istream_iterator<std::string>(stream), std::istream_iterator<std::string>()};
        if (words.empty()) {
            continue;
        }
        if (words.size() == 1 && words.front() == "exit") {
            break;
        }
        try {
            Execute(words, graph, output);
        } catch (const std::logic_error& error) {
            output << "Error: " << error.what() << '\n';
        }
    }
    return 0;
}

}  // namespace generics
