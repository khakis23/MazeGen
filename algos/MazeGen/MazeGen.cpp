#include "MazeGen.h"


MazeGen::MazeGen(int gridSize, std::optional<int> seed):
    numVerts(gridSize * gridSize),
    gridSize(abs(gridSize)),
    rng(seed ? *seed : std::random_device{}()),
    ds(numVerts),
    dist(0, 2 * gridSize * (gridSize - 1 ))
{
    allEdges.reserve(numVerts);

    // generate all edges
    for (int row = 0; row < gridSize; row++) {
        for (int col = 0; col < gridSize; col++) {
            int vertex = col + row * gridSize;

            // vertical edges
            if (int vertBelow = col + (row + 1) * gridSize; vertBelow < numVerts) {
                allEdges.emplace_back(Edge(vertex, vertBelow));
                keep.emplace(vertex, vertBelow);
            }

            // horizontal edges
            if (int vertRight = vertex + 1; vertRight < gridSize * (row + 1)) {
                allEdges.emplace_back(Edge(vertex, vertRight));
                keep.emplace(vertex, vertRight);
            }
        }
    }
}


void MazeGen::generateMaze() {
    // while there is not a path from all vertices on graph
    while (ds.getNumSets() > 1) {
        /*** pull a random edge from the allEdges array ***/

        // generate random number
        int randNum = dist(rng);
        auto& optional = allEdges[randNum];

        // check if this random edge has been used already
        if (!optional)
            continue;
        Edge randEdge = *optional;
        /*** ***/

        // check if there is a path from vertex to vertex
        if (ds.find(randEdge.first) == ds.find(randEdge.second))
            continue;

        // if there is not then create a path
        ds.unionSets(randEdge.first, randEdge.second);
        keep.erase(randEdge);
        allEdges[randNum] = std::nullopt;
    }
}


std::vector<std::vector<bool>> MazeGen::getGrid() const {
    /*** convert NxN edges to MxM grid maze ***/
    const int mazeGridSize = 2 * gridSize + 1;
    std::vector mazeGrid(mazeGridSize, std::vector<bool>(mazeGridSize, false));

    /*
     * Iterate over all edges that are kept, placing either a horizontal 1x3 or
     * vertical 3x1 block on the boolean maze grid.
     */
    for (auto& edge : keep) {
        // vertx number (0-gridSize)
        const int node = edge.first;
        const int neighbor = edge.second;

        // get the vertices' position on new MxM grid
        const int nodeRow = 2 * (node / gridSize) + 1;
        const int nodeCol = 2 * (node % gridSize) + 1;
        const int neighborRow = 2 * (neighbor / gridSize) + 1;
        const int neighborCol = 2 * (neighbor % gridSize) + 1;

        // determine the space in between node and its neighbor
        const int rowCenter = (nodeRow + neighborRow) / 2;
        const int colCenter = (nodeCol + neighborCol) / 2;

        // vertically separated vertices (one on top, other below)
        if (nodeRow != neighborRow)
            for (int i = 0; i < 3; i ++)
                mazeGrid[rowCenter][colCenter - 1 + i] = true;
        // horizontally separated vertices (next to each other)
        else
            for (int i = 0; i < 3; i ++)
                mazeGrid[rowCenter - 1 + i][colCenter] = true;
    }
    return mazeGrid;
}
