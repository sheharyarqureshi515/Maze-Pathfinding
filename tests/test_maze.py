"""Run the compiled maze program with keyboard input and temporary maps."""
from collections import deque
import os
from pathlib import Path
import re
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
PROGRAM = ROOT / ("maze_game.exe" if os.name == "nt" else "maze_game")
MAP = (ROOT / "maze.txt").read_text()
GRID = [row.ljust(10) for row in MAP.splitlines()]


def play(maze, commands="2\n0\n"):
    with tempfile.TemporaryDirectory() as folder:
        (Path(folder) / "maze.txt").write_bytes(maze.encode("ascii"))
        result = subprocess.run([PROGRAM], cwd=folder, text=True, input=commands,
                                capture_output=True, timeout=5, check=True)
        return result.stdout


def paths(text):
    return [[(int(r), int(c)) for r, c in re.findall(r"\[(\d+),(\d+)\]", line)]
            for line in text.splitlines() if line.startswith("Path: ")]


class MazeTests(unittest.TestCase):
    def test_lf_and_crlf(self):
        reference = (ROOT / "docs/example-run.txt").read_text()
        for ending in ("\n", "\r\n"):
            with self.subTest(ending=ending):
                self.assertEqual(play(ending.join(MAP.splitlines())), reference)

    def test_route_lengths_and_valid_moves(self):
        output = play(MAP)
        routes = paths(output)
        self.assertEqual([len(path)-1 for path in routes], [20, 22])
        for route in routes:
            self.assertEqual((route[0], route[-1]), ((0, 4), (9, 3)))
            self.assertEqual(len(set(route)), len(route))
            for r, c in route:
                self.assertTrue(0 <= r < 11 and 0 <= c < 10)
                self.assertNotEqual(GRID[r][c], "*")
            for (r, c), (y, x) in zip(route, route[1:]):
                self.assertEqual(abs(y-r) + abs(x-c), 1)

    def test_farthest_shortest_distance(self):
        # Independent distance map for the 40 cells reachable from the exit.
        q = deque([(0, 4)])
        distance = {(0, 4): 0}
        while q:
            r, c = q.popleft()
            for y, x in ((r-1, c), (r+1, c), (r, c-1), (r, c+1)):
                if (0 <= y < len(GRID) and 0 <= x < len(GRID[y])
                        and GRID[y][x] != "*" and (y, x) not in distance):
                    distance[y, x] = distance[r, c] + 1
                    q.append((y, x))
        self.assertEqual(len(distance), 40)
        bfs, dfs = paths(play(MAP))
        self.assertEqual(distance[bfs[-1]], max(distance.values()))
        self.assertEqual(len(bfs) - 1, distance[bfs[-1]])
        self.assertGreater(len(dfs) - 1, distance[dfs[-1]])

    def test_single_cell_and_no_exit(self):
        self.assertEqual(paths(play(" \n")), [[(0, 0)], [(0, 0)]])
        self.assertIn("No exit found", play("***\n* *\n***\n"))

    def test_dimensions(self):
        self.assertEqual(len(paths(play(" " + "*"*99 + "\r\n"))), 2)
        for maze in ("", " "*101, " \n"*101):
            self.assertIn("Failed to load maze", play(maze))

    def test_manual_points_only_count_once(self):
        # Starting on either of the two cells, these moves collect both digits.
        output = play("17\n", "1\nd\na\nd\na\n")
        scores = re.findall(r"Score: (\d+)", output)
        self.assertEqual(scores[-2:], ["8", "8"])

    def test_invalid_choice_and_end_of_input(self):
        self.assertIn("Enter 0, 1 or 2", play(MAP, "hello\n0\n"))
        self.assertIn("Enter move", play(MAP, "1\n"))


if __name__ == "__main__":
    unittest.main()
