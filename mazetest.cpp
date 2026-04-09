#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include <algorithm>
#include <deque>
#include <random>

#include "solver.h"

const std::vector<std::string> BasicMaze = {
    "++++++++++++++++++++++",
    "+   +   ++ ++     +   ",
    "+ +   +       +++ + ++",
    "+ + +  ++  ++++   + ++",
    "+++ ++++++    +++ +  +",
    "+          ++  ++    +",
    "+++++ ++++++   +++++ +",
    "+     +   +++++++  + +",
    "+ +++++++      S +   +",
    "+                + +++",
    "++++++++++++++++++ +++"
};

// This maze is purposefully unsolveable
const std::vector<std::string> BrokenMaze = {
    "++++++",
    "+    +",
    "+    +",
    "+ S  +",
    "+    +",
    "++++++",
};

// Open 7x7 grid with one exit at bottom-right.
// Shortest path from S(1,1) to exit(5,6) = 9 steps.
// Number of shortest paths = C(8,4) = 70.
const std::vector<std::string> CountMaze = {
    "+++++++",
    "+S    +",
    "+     +",
    "+     +",
    "+     +",
    "+      ",
    "+++++++",
};

const std::vector<std::string> BigMaze = {
    "+++++++++++++++++++++++++++++++++++++++++++++++++++",
    "    +         +   +       +     +     +   + +     +",
    "+++ + +++++++ + + + +++ + +++ + + +++ + + + + +++ +",
    "+ + +   +     + + + +   +     + +   +   +   + + + +",
    "+ + +++++ +++ + + + + + +++++++ +++ +++++++++ + + +",
    "+ +   +   +   + +   + + +   + + +   +       +   + +",
    "+ +++ + +++++++ +++++ +++ + + + + +++ +++++ +++ + +",
    "+     +       + +     +   + +     +   +   +     + +",
    "+ +++++ +++++ + + +++ + +++ +++++ + +++ + +++++++ +",
    "+ +     +     + +   + +   +     + + +   +         +",
    "+ +++++++ +++ + +++ + +++ +++++ +++ + +++++ +++++++",
    "+       + +   + +   +   +   + + +   +     + +     +",
    "+++++++ + +++++ + +++++++++ + + + +++++++ + + +++ +",
    "+ S   + +       +         + + + + +   +   + + +   +",
    "+ + + + +++++++++++++++ +++ + + + + +++ +++ + + +++",
    "+ + + +       +       +       + + + +   +   + +   +",
    "+++ + +++++++ + +++++ +++++++ + + + + +++++++ +++ +",
    "+   + +   +   +     +       + +     +           + +",
    "+ +++++ + + +++++++ +++++++ +++++++++++++++++++++ +",
    "+       +           +                              ",
    "+++++++++++++++++++++++++++++++++++++++++++++++++++",
};

static bool
findChar(const std::vector<std::string> &m, char c, int &x, int &y) {
    for (int i = 0; i < m.size(); i++) {
        auto v = m[i].find(c);
        if (v != std::string::npos) {
            y = i;
            x = static_cast<int>(v);
            return true;
        }
    }
    return false;
}

static void checkMazeAny(const std::vector<std::string> &testmaze) {
    auto theMaze = testmaze;

    // ensure the maze has a starting position
    // (this is a test for my code, not the student's)
    int startx = -1, starty = -1;
    REQUIRE(findChar(theMaze, 'S', startx, starty));
    REQUIRE(starty >= 0);
    REQUIRE(starty < theMaze.size());
    REQUIRE(startx >= 0);
    REQUIRE(startx < theMaze[0].size());

    // A solution should be found
    bool found = solveMazeAny(theMaze);
    REQUIRE(found);

    // ensure the solution is the same size as
    // the one given to the user.
    REQUIRE_EQ(testmaze.size(), theMaze.size());
    for (int y = 0; y < testmaze.size(); y++)
        REQUIRE_EQ(testmaze[y].size(), theMaze[y].size());

    // Make sure the solution didn't walk through walls
    for (int y = 0; y < theMaze.size(); y++)
        for (int x = 0; x < theMaze[y].size(); x++)
            if (testmaze[y][x] == '+')
                REQUIRE_EQ(testmaze[y][x], theMaze[y][x]);

    // Check the starting square (it should be 'X' now)
    REQUIRE_EQ(theMaze[starty][startx], 'X');

    std::set<std::pair<int, int> > visited;
    std::deque<std::pair<int, int> > workqueue;
    workqueue.emplace_back(startx, starty);

    bool solutionFound = false;

    while (!workqueue.empty()) {
        auto pos = workqueue.front();
        workqueue.pop_front();


        if (visited.contains(pos)) {
            // We have been here before, skip.
            continue;
        }

        if (pos.second < 0 || pos.second >= theMaze.size() ||
            pos.first < 0 || pos.first >= theMaze[pos.second].size()) {
            // off the edge, skip.
            continue;
        }

        if (theMaze[pos.second][pos.first] != 'X') {
            // this isn't on the path, skip.
            continue;
        }

        if (pos.first == 0 || pos.second == 0 ||
            pos.second == theMaze.size() - 1 ||
            pos.first == theMaze[pos.second].size() - 1) {
            // This is a square on the path AND on the edge.
            solutionFound = true;
        }

        // leave breadcrumb
        visited.insert(pos);

        // search around this square for another one on the path
        workqueue.emplace_back(pos.first + 1, pos.second + 0);
        workqueue.emplace_back(pos.first - 1, pos.second + 0);
        workqueue.emplace_back(pos.first + 0, pos.second + 1);
        workqueue.emplace_back(pos.first + 0, pos.second - 1);
    }

    // If the test below fails, it means I followed your path and did not find
    // an exit square.
    REQUIRE(solutionFound);
}

TEST_CASE("solveMazeAny-basic") {
    checkMazeAny(BasicMaze);
}

TEST_CASE("solveMazeAny-big") {
    checkMazeAny(BigMaze);
}

TEST_CASE("solveMazeAny-unsolveable") {
    auto theMaze = BrokenMaze;
    REQUIRE_FALSE(solveMazeAny(theMaze));
}

// buildDistanceMap tests use CountMaze (7x7, S at x=1 y=1, exit at x=6 y=5)
// and BrokenMaze (enclosed, S at x=2 y=3).
TEST_CASE("buildDistanceMap-basic") {
    auto theMaze = CountMaze;
    auto dist = buildDistanceMap(theMaze);

    REQUIRE_EQ(dist[1][1], 0);  // S has distance 0
    REQUIRE_EQ(dist[1][2], 1);  // right of S
    REQUIRE_EQ(dist[2][1], 1);  // below S
    REQUIRE_EQ(dist[5][6], 9);  // exit cell
    REQUIRE_EQ(dist[0][0], -1); // corner wall
    REQUIRE_EQ(dist[1][0], -1); // left wall
}

TEST_CASE("buildDistanceMap-unsolveable") {
    auto theMaze = BrokenMaze;
    auto dist = buildDistanceMap(theMaze);

    REQUIRE_EQ(dist[3][2], 0);  // S has distance 0
    REQUIRE_EQ(dist[1][1], 3);  // interior cell reachable in 3 steps
    REQUIRE_EQ(dist[0][0], -1); // corner wall unreachable
}

void checkMazeShortest(const std::vector<std::string> &testmaze, int expectedPathLength) {
    auto theMaze = testmaze;

    // ensure the maze has a starting position
    // (this is a test for my code, not the student's)
    int startx = -1, starty = -1;
    REQUIRE(findChar(theMaze, 'S', startx, starty));
    REQUIRE(starty >= 0);
    REQUIRE(starty < theMaze.size());
    REQUIRE(startx >= 0);
    REQUIRE(startx < theMaze[0].size());

    // A solution should be found
    bool found = solveMazeShortest(theMaze);
    REQUIRE(found);

    // ensure the solution is the same size as
    // the one given to the user.
    REQUIRE_EQ(testmaze.size(), theMaze.size());
    for (int y = 0; y < testmaze.size(); y++)
        REQUIRE_EQ(testmaze[y].size(), theMaze[y].size());

    // Make sure the solution didn't walk through walls
    for (int y = 0; y < theMaze.size(); y++)
        for (int x = 0; x < theMaze[y].size(); x++)
            if (testmaze[y][x] == '+')
                REQUIRE_EQ(testmaze[y][x], theMaze[y][x]);

    // Check the starting square (it should be 'X' now)
    REQUIRE_EQ(theMaze[starty][startx], 'X');

    std::set<std::pair<int, int> > visited;
    std::deque<std::pair<int, int> > workqueue;
    workqueue.emplace_back(startx, starty);

    bool solutionFound = false;

    while (!workqueue.empty()) {
        auto pos = workqueue.front();
        workqueue.pop_front();


        if (visited.contains(pos)) {
            // We have been here before, skip.
            continue;
        }

        if (pos.second < 0 || pos.second >= theMaze.size() ||
            pos.first < 0 || pos.first >= theMaze[pos.second].size()) {
            // off the edge, skip.
            continue;
        }

        if (theMaze[pos.second][pos.first] != 'X') {
            // this isn't on the path, skip.
            continue;
        }

        if (pos.first == 0 || pos.second == 0 ||
            pos.second == theMaze.size() - 1 ||
            pos.first == theMaze[pos.second].size() - 1) {
            // This is a square on the path AND on the edge.
            solutionFound = true;
        }

        // leave breadcrumb
        visited.insert(pos);

        // search around this square for another one on the path
        workqueue.emplace_back(pos.first + 1, pos.second + 0);
        workqueue.emplace_back(pos.first - 1, pos.second + 0);
        workqueue.emplace_back(pos.first + 0, pos.second + 1);
        workqueue.emplace_back(pos.first + 0, pos.second - 1);
    }

    // If the test below fails, it means I followed your path and did not find
    // an exit square.
    REQUIRE(solutionFound);
    REQUIRE_EQ(visited.size(), expectedPathLength);
}

TEST_CASE("solveMazeShortest-basic") {
    checkMazeShortest(BasicMaze, 52);
}

TEST_CASE("solveMazeShortest-big") {
    checkMazeShortest(BigMaze, 65);
}

TEST_CASE("solveMazeShortest-unsolveable") {
    auto theMaze = BrokenMaze;
    REQUIRE_FALSE(solveMazeShortest(theMaze));
}

