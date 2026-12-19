#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <list>
#include <memory>
#include <ostream>
#include <set>
#include <stdexcept>
#include <tuple>
#include <type_traits>
#include <utility>

#include "generics/iterator_range.hpp"

namespace generics {

/// Simple undirected graph. Each edge occurs once, with its smaller endpoint first.
template <class T>
class Graph {
public:
    using value_type = T;
    using edge_type = std::pair<T, T>;
    using size_type = std::size_t;

private:
    using VerticesSet = std::set<T>;
    using EdgeList = std::list<edge_type>;
    enum class View : std::uint8_t { Vertices, Edges, Incident, Neighbors };

    // Keys stay read-only even in a mutable graph: writing through a cursor
    // could break the sorted order or disconnect an edge from its vertex.
    template <View Mode, bool Constant>
    class Iterator {
        friend class Graph;
        template <View, bool> friend class Iterator;
        static constexpr bool kVertices = Mode == View::Vertices;
        static constexpr bool kFiltered = Mode == View::Incident || Mode == View::Neighbors;
        using Storage = std::conditional_t<kVertices, VerticesSet, EdgeList>;
        using Cursor = typename Storage::const_iterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::conditional_t<kVertices || Mode == View::Neighbors, T, edge_type>;
        using difference_type = std::ptrdiff_t;
        using pointer = const value_type*;
        using reference = const value_type&;
        using const_type = Iterator<Mode, true>;

        Iterator() = default;

        template <bool Enabled = Constant, std::enable_if_t<Enabled, int> = 0>
        Iterator(const Iterator<Mode, false>& other)
            : owner_(other.owner_), current_(other.current_), focus_(other.focus_) {}

        reference operator*() const {
            if constexpr (Mode == View::Neighbors) {
                return current_->first == *focus_ ? current_->second : current_->first;
            } else {
                return *current_;
            }
        }

        pointer operator->() const { return std::addressof(**this); }

        Iterator& operator++() {
            ++current_;
            SkipUnrelated();
            return *this;
        }

        Iterator& operator--() {
            --current_;
            if constexpr (kFiltered) {
                while (!TouchesFocus()) {
                    --current_;
                }
            }
            return *this;
        }

        Iterator operator++(int) {
            auto previous = *this;
            ++*this;
            return previous;
        }

        Iterator operator--(int) {
            auto previous = *this;
            --*this;
            return previous;
        }

        template <bool Other>
        bool operator==(const Iterator<Mode, Other>& right) const {
            return owner_ == right.owner_ && focus_ == right.focus_ && current_ == right.current_;
        }

        template <bool Other>
        bool operator!=(const Iterator<Mode, Other>& right) const { return !(*this == right); }

    private:
        Iterator(const Graph* owner, Cursor current, const T* focus = nullptr)
            : owner_(owner), current_(current), focus_(focus) {
            SkipUnrelated();
        }

        bool TouchesFocus() const { return current_->first == *focus_ || current_->second == *focus_; }

        void SkipUnrelated() {
            if constexpr (kFiltered) {
                while (current_ != owner_->edges_.end() && !TouchesFocus()) {
                    ++current_;
                }
            }
        }

        const Graph* owner_ = nullptr;
        Cursor current_{};
        const T* focus_ = nullptr;
    };

public:
    using iterator = Iterator<View::Vertices, false>;
    using const_iterator = typename iterator::const_type;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using edge_iterator = Iterator<View::Edges, false>;
    using const_edge_iterator = typename edge_iterator::const_type;
    using incident_iterator = Iterator<View::Incident, false>;
    using const_incident_iterator = typename incident_iterator::const_type;
    using neighbor_iterator = Iterator<View::Neighbors, false>;
    using const_neighbor_iterator = typename neighbor_iterator::const_type;

    Graph() = default;
    Graph(const Graph&) = default;
    Graph& operator=(const Graph&) = default;
    ~Graph() = default;

    bool empty() const noexcept { return vertices_.empty(); }
    size_type VertexCount() const noexcept { return vertices_.size(); }
    size_type EdgeCount() const noexcept { return edges_.size(); }

    void clear() noexcept {
        edges_.clear();
        vertices_.clear();
    }

    bool HasVertex(const T& vertex) const { return vertices_.find(vertex) != vertices_.end(); }

    bool HasEdge(const T& left, const T& right) const {
        auto edge = Canonical(left, right);
        auto position = LowerBound(edge);
        return position != edges_.end() && *position == edge;
    }

    size_type VertexDegree(const T& vertex) const {
        auto incident = IncidentEdges(vertex);
        return static_cast<size_type>(std::distance(incident.begin(), incident.end()));
    }

    /// The edge itself is counted at both endpoints. No other edge can share both.
    size_type EdgeDegree(const T& left, const T& right) const {
        if (!HasEdge(left, right)) {
            throw std::out_of_range("Edge does not exist");
        }
        return (VertexDegree(left) - 1) + (VertexDegree(right) - 1);
    }

    void AddVertex(const T& vertex) {
        if (!vertices_.insert(vertex).second) {
            throw std::invalid_argument("Duplicate vertex");
        }
    }

    void AddEdge(const T& left, const T& right) {
        RequireVertex(left);
        RequireVertex(right);
        if (left == right) {
            throw std::invalid_argument("Self-loops are not allowed");
        }
        auto edge = Canonical(left, right);
        auto position = LowerBound(edge);
        if (position != edges_.end() && *position == edge) {
            throw std::invalid_argument("Duplicate edge");
        }
        edges_.insert(position, std::move(edge));
    }

    void RemoveVertex(const T& vertex) {
        erase(const_iterator(this, RequireVertex(vertex)));
    }

    void RemoveEdge(const T& left, const T& right) {
        auto edge = Canonical(left, right);
        auto position = LowerBound(edge);
        if (position == edges_.end() || *position != edge) {
            throw std::out_of_range("Edge does not exist");
        }
        edges_.erase(position);
    }

    /// Erase the vertex and all incident edges. Return its successor.
    iterator erase(const_iterator position) {
        if (position.owner_ != this || position == end()) {
            throw std::invalid_argument("Invalid vertex iterator");
        }
        edges_.remove_if([&](const edge_type& edge) {
            return edge.first == *position || edge.second == *position;
        });
        return iterator(this, vertices_.erase(position.current_));
    }

    edge_iterator erase(const_edge_iterator position) {
        if (position.owner_ != this || position == Edges().end()) {
            throw std::invalid_argument("Invalid edge iterator");
        }
        return edge_iterator(this, edges_.erase(position.current_));
    }

    iterator begin() { return iterator(this, vertices_.begin()); }
    iterator end() { return iterator(this, vertices_.end()); }
    const_iterator begin() const { return const_iterator(this, vertices_.begin()); }
    const_iterator end() const { return const_iterator(this, vertices_.end()); }
    const_iterator cbegin() const { return begin(); }
    const_iterator cend() const { return end(); }
    reverse_iterator rbegin() { return reverse_iterator(end()); }
    reverse_iterator rend() { return reverse_iterator(begin()); }
    const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
    const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
    const_reverse_iterator crbegin() const { return rbegin(); }
    const_reverse_iterator crend() const { return rend(); }

    auto Edges() { return EdgeRange<edge_iterator>(); }
    auto Edges() const { return EdgeRange<const_edge_iterator>(); }
    auto IncidentEdges(const T& vertex) { return EdgeRange<incident_iterator>(std::addressof(*RequireVertex(vertex))); }
    auto IncidentEdges(const T& vertex) const { return EdgeRange<const_incident_iterator>(std::addressof(*RequireVertex(vertex))); }
    auto Neighbors(const T& vertex) { return EdgeRange<neighbor_iterator>(std::addressof(*RequireVertex(vertex))); }
    auto Neighbors(const T& vertex) const { return EdgeRange<const_neighbor_iterator>(std::addressof(*RequireVertex(vertex))); }

    friend bool operator==(const Graph& left, const Graph& right) {
        return left.vertices_ == right.vertices_ && left.edges_ == right.edges_;
    }

    friend bool operator<(const Graph& left, const Graph& right) {
        return std::tie(left.vertices_, left.edges_) < std::tie(right.vertices_, right.edges_);
    }

    friend bool operator!=(const Graph& left, const Graph& right) { return !(left == right); }
    friend bool operator>(const Graph& left, const Graph& right) { return right < left; }
    friend bool operator<=(const Graph& left, const Graph& right) { return !(right < left); }
    friend bool operator>=(const Graph& left, const Graph& right) { return !(left < right); }

    friend std::ostream& operator<<(std::ostream& output, const Graph& graph) {
        output << "Vertices:";
        std::for_each(graph.begin(), graph.end(), [&](const T& vertex) { output << ' ' << vertex; });
        output << "\nEdges:";
        auto edges = graph.Edges();
        std::for_each(edges.begin(), edges.end(), [&](const edge_type& edge) {
            output << " (" << edge.first << ", " << edge.second << ')';
        });
        return output;
    }

private:
    static edge_type Canonical(const T& left, const T& right) {
        return right < left ? edge_type{right, left} : edge_type{left, right};
    }

    auto LowerBound(const edge_type& edge) const {
        return std::lower_bound(edges_.begin(), edges_.end(), edge);
    }

    auto RequireVertex(const T& vertex) const {
        auto found = vertices_.find(vertex);
        if (found == vertices_.end()) {
            throw std::out_of_range("Vertex does not exist");
        }
        return found;
    }

    template <class Cursor>
    IteratorRange<Cursor> EdgeRange(const T* focus = nullptr) const {
        return {Cursor(this, edges_.begin(), focus), Cursor(this, edges_.end(), focus)};
    }

    VerticesSet vertices_;
    EdgeList edges_;
};

}  // namespace generics
