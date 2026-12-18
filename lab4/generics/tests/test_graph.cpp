#include <gtest/gtest.h>

#include <algorithm>
#include <iterator>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include "generics/graph.hpp"

namespace generics {
namespace {

using Network = Graph<int>;
using Edge = Network::edge_type;

Network Example() {
    Network graph;
    for (int vertex : {5, 3, 1, 2, 6, 4}) {
        graph.AddVertex(vertex);
    }
    graph.AddEdge(5, 4);
    graph.AddEdge(4, 3);
    graph.AddEdge(1, 3);
    graph.AddEdge(2, 1);
    graph.AddEdge(5, 3);
    graph.AddEdge(2, 4);
    return graph;
}

template <class Range, class Value>
void CheckTraversal(Range&& range, std::vector<Value> expected) {
    using Cursor = decltype(range.begin());
    using Traits = std::iterator_traits<Cursor>;
    static_assert(std::is_same_v<typename Traits::iterator_category, std::bidirectional_iterator_tag>);
    static_assert(std::is_same_v<typename Traits::reference, const Value&>);
    EXPECT_EQ(std::vector<Value>(range.begin(), range.end()), expected);
    EXPECT_EQ(std::vector<Value>(range.cbegin(), range.cend()), expected);
    EXPECT_EQ(range.begin(), range.cbegin());
    EXPECT_EQ(range.cend(), range.end());
    std::reverse(expected.begin(), expected.end());
    EXPECT_EQ(std::vector<Value>(range.rbegin(), range.rend()), expected);
    EXPECT_EQ(std::vector<Value>(range.crbegin(), range.crend()), expected);
    if (!expected.empty()) {
        auto cursor = range.end();
        EXPECT_EQ(cursor--, range.end());
        EXPECT_EQ(*cursor++, expected.front());
        EXPECT_EQ(cursor, range.end());
    }
}

TEST(Graph, EmptyAndIsolatedVertices) {
    Network graph;
    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.begin(), graph.end());
    EXPECT_EQ(graph.Edges().begin(), graph.Edges().end());
    graph.AddVertex(7);
    EXPECT_FALSE(graph.empty());
    EXPECT_EQ(graph.VertexDegree(7), 0u);
    CheckTraversal(graph.Neighbors(7), std::vector<int>{});
    CheckTraversal(graph.IncidentEdges(7), std::vector<Edge>{});
}

TEST(Graph, EdgesAreUndirectedAndDegreesExcludeTheEdgeItself) {
    auto graph = Example();
    EXPECT_EQ(graph.VertexCount(), 6u);
    EXPECT_EQ(graph.EdgeCount(), 6u);
    EXPECT_TRUE(graph.HasVertex(4));
    EXPECT_FALSE(graph.HasVertex(9));
    EXPECT_TRUE(graph.HasEdge(1, 3));
    EXPECT_TRUE(graph.HasEdge(3, 1));
    EXPECT_FALSE(graph.HasEdge(1, 4));
    EXPECT_FALSE(graph.HasEdge(7, 9));
    EXPECT_EQ(graph.VertexDegree(3), 3u);
    EXPECT_EQ(graph.EdgeDegree(4, 3), 4u);
    EXPECT_EQ(graph.EdgeDegree(1, 2), 2u);
    EXPECT_EQ(graph.VertexDegree(6), 0u);
}

TEST(Graph, AllFourViewsInBothDirections) {
    auto graph = Example();
    const auto& readOnly = graph;
    const std::vector<int> vertices{1, 2, 3, 4, 5, 6};
    const std::vector<Edge> edges{{1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 5}};
    const std::vector<Edge> incident{{1, 3}, {3, 4}, {3, 5}};
    const std::vector<int> neighbors{1, 4, 5};
    CheckTraversal(graph, vertices);
    CheckTraversal(readOnly, vertices);
    CheckTraversal(graph.Edges(), edges);
    CheckTraversal(readOnly.Edges(), edges);
    CheckTraversal(graph.IncidentEdges(3), incident);
    CheckTraversal(readOnly.IncidentEdges(3), incident);
    CheckTraversal(graph.Neighbors(3), neighbors);
    CheckTraversal(readOnly.Neighbors(3), neighbors);
    CheckTraversal(graph.Neighbors(6), std::vector<int>{});
    EXPECT_NE(graph.Neighbors(1).end(), graph.Neighbors(3).end());
    EXPECT_EQ(graph.Edges().begin()->second, 2);
}

TEST(Graph, EraseReturnsSuccessorAndRemovesIncidentEdges) {
    auto graph = Example();
    auto nextEdge = graph.erase(graph.Edges().cbegin());
    EXPECT_EQ(*nextEdge, Edge(1, 3));
    EXPECT_FALSE(graph.HasEdge(2, 1));
    auto nextVertex = graph.erase(std::find(graph.begin(), graph.end(), 3));
    EXPECT_EQ(*nextVertex, 4);
    EXPECT_EQ(graph.EdgeCount(), 2u);
    EXPECT_FALSE(graph.HasVertex(3));
    EXPECT_FALSE(graph.HasEdge(1, 3));
    EXPECT_FALSE(graph.HasEdge(3, 5));
    EXPECT_EQ(graph.erase(std::prev(graph.end())), graph.end());
    EXPECT_EQ(graph.erase(std::prev(graph.Edges().end())), graph.Edges().end());
}

TEST(Graph, RemoveByValueAndClear) {
    auto graph = Example();
    graph.RemoveEdge(3, 1);
    EXPECT_FALSE(graph.HasEdge(1, 3));
    graph.RemoveVertex(4);
    EXPECT_EQ(graph.VertexCount(), 5u);
    EXPECT_EQ(graph.EdgeCount(), 2u);
    graph.clear();
    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.EdgeCount(), 0u);
    graph.AddVertex(42);
    EXPECT_TRUE(graph.HasVertex(42));
}

TEST(Graph, CopyAssignmentAndLexicographicComparison) {
    const auto original = Example();
    Network copy(original);
    Network assigned;
    assigned.AddVertex(99);
    assigned = copy;
    EXPECT_EQ(original, assigned);
    EXPECT_LE(original, copy);
    EXPECT_GE(original, copy);
    assigned.RemoveEdge(4, 5);
    EXPECT_NE(original, assigned);
    EXPECT_GT(original, assigned);
    EXPECT_LT(assigned, original);
    copy.AddVertex(7);
    EXPECT_GT(copy, original);
    EXPECT_EQ(original.VertexCount(), 6u);
    EXPECT_EQ(original.EdgeCount(), 6u);
}

TEST(Graph, InvalidOperationsKeepGraphUnchanged) {
    auto graph = Example();
    const auto before = graph;
    EXPECT_THROW(graph.AddVertex(1), std::invalid_argument);
    EXPECT_THROW(graph.AddEdge(1, 1), std::invalid_argument);
    EXPECT_THROW(graph.AddEdge(2, 1), std::invalid_argument);
    EXPECT_THROW(graph.AddEdge(2, 9), std::out_of_range);
    EXPECT_THROW(graph.VertexDegree(9), std::out_of_range);
    EXPECT_THROW(graph.EdgeDegree(1, 4), std::out_of_range);
    EXPECT_THROW(graph.RemoveVertex(7), std::out_of_range);
    EXPECT_THROW(graph.RemoveEdge(3, 2), std::out_of_range);
    EXPECT_THROW(graph.erase(graph.end()), std::invalid_argument);
    EXPECT_THROW(graph.erase(before.begin()), std::invalid_argument);
    EXPECT_THROW(graph.erase(graph.Edges().end()), std::invalid_argument);
    EXPECT_THROW(graph.erase(before.Edges().begin()), std::invalid_argument);
    EXPECT_EQ(graph, before);
}

TEST(Graph, StringKeysAndStreamOutput) {
    Graph<std::string> graph;
    graph.AddVertex("Vilnius");
    graph.AddVertex("Brest");
    graph.AddVertex("Minsk");
    graph.AddEdge("Vilnius", "Brest");
    graph.AddEdge("Minsk", "Brest");
    auto neighbors = graph.Neighbors(std::string("Brest"));
    EXPECT_EQ(neighbors.begin()->size(), 5u);
    std::ostringstream stream;
    stream << graph;
    EXPECT_EQ(stream.str(), "Vertices: Brest Minsk Vilnius\nEdges: (Brest, Minsk) (Brest, Vilnius)");
}

}  // namespace
}  // namespace generics
