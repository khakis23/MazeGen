#ifndef MAZES_MAZEGEN_H
#define MAZES_MAZEGEN_H

#include <random>
#include <optional>
#include <set>
#include "DisjointSets/DisjointSet.h"


/**
 * Represents an undirected edge between two vertices.
 */
struct Edge {
    std::set<int> e;
    int first;
    int second;

    Edge(int a, int b) : e{a, b}, first(a), second(b) {}

    /**
     * For ordering inside std::set (specifically the 'keep' set).
     */
    bool operator<(const Edge& other) const {
        return other.e < this->e;
    }
};


/**
 * Generates a random maze using a disjoint-set (union–find) structure.
 */
class MazeGen {
public:
    /**
     * @brief Construct a maze generator for an NxN grid.
     *        Optionally accepts a random seed for reproducibility.
     *
     * @param gridSize  NxN grid size of the edges
     *                  NOTE: Reconstructing maze using getGrid() will produce a
     *                        MxM grid of size: this->gridSize * 2 + 1
     * @param seed      (optional) seed reproducible edge generation
     */
    MazeGen(int gridSize, std::optional<int> seed = std::nullopt);

    /**
     * @brief Randomly generate a maze by removing edges in a disjoint set.
     */
    void generateMaze();

    /**
     * @brief get the most recently generated maze.
     *
     * @return grid maze as MxM 2D vector<bool>
     *            - true: blocked path (unwalkable)
     *            - false: unblocked path (walkable)
     */
    std::vector<std::vector<bool>> getGrid() const;

private:
    // Edge dimension (NxN)
    int gridSize;
    // Total number of graph vertices
    int numVerts;

    /**
     * Initially all possible edges in the grid graph.
     * Removed/used edges show up as std::optional.
     */
    std::vector<std::optional<Edge>> allEdges;

    // Edges kept in the final maze (unwalkable edges)
    std::set<Edge> keep;

    // Used for finding/guatenteeing a path from all possible points on the graph
    DisjointSet<int> ds;

    // Random number generation
    std::mt19937 rng;
    std::uniform_int_distribution<int> dist;
};


#endif // MAZES_MAZEGEN_H