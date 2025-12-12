# Advent of Code 2025
My solutions to the [Advent of Code 2025](https://adventofcode.com/2025) challenges.

My goal was to refresh and improve my C++ knowledge. Therefore, all solutions are written in C++ using only the standard library (except day 10, part 2).

## Structure

The repository is organized with each day in its own directory:
```
dayXX/
├── input
├── part1/
│   └── solution.cpp
└── part2/
    └── solution.cpp
```

Each solution reads its input from the file at `../input`.

## Topics

Here is what topics, techniques and concepts I repeated/learned about on each day:
<table>
    <tr>
        <td>Day</td>
        <td>Progress (max. ⭐⭐)
        <td>Topics</td>
    </tr>
    <tr>
        <td>1-3</td>
        <td>⭐⭐</td>
        <td>File reading, parsing, substr, structs</td>
    </tr>
    <tr>
        <td>4</td>
        <td>⭐⭐</td>
        <td>Templates, iterators</td>
    </tr>
    <tr>
        <td>5</td>
        <td>⭐⭐</td>
        <td>Classes, static methods, std::set</td>
    </tr>
    <tr>
        <td>6</td>
        <td>⭐⭐</td>
        <td>Exception throwing</td>
    </tr>
    <tr>
        <td>7</td>
        <td>⭐⭐</td>
        <td>Memoization, std::map, typedef</td>
    </tr>
    <tr>
        <td>8</td>
        <td>⭐⭐</td>
        <td>Pointers and references, reference invalidation, operator overloading</td>
    </tr>
    <tr>
        <td>9</td>
        <td>⭐⭐</td>
        <td>Lambdas, std::queue, Flood Fill Algorithm</td>
    </tr>
    <tr>
        <td>10</td>
        <td>⭐⭐</td>
        <td>BFS, A* Algorithm, std::priority_queue, Z3 library, Linking</td>
    </tr>
    <tr>
        <td>11</td>
        <td>⭐⭐</td>
        <td>Reference invalidation, Dynamic Programming</td>
    </tr>
    <tr>
        <td>12</td>
        <td>⭐⭐</td>
        <td>Analyzing input data, primary school math ;)</td>
    </tr>
</table>

## My review
This challenge improved my C++ by a lot. I repeated core concepts so that I became able to fluently type out the algorithms quicker and quicker as the days progressed. Compared to Python, my main programming language, I realized again how low level standard C++ is, especially for parsing, which is a ton easier and quicker to write in Python.
One thing I got caught off guard by twice (days 8 and 11) is reference invalidation, which I wasn't really aware of before. What I mean by that is that storing objects in containers such as vectors or maps, adding or removing elements might change the addresses of these objects, which causes references/pointers to them to become invalid. I learned to be very careful here, and how to circumvent the problem e.g. by avoiding unnecessary container updates or using fixed references (such as the keys of a map) instead.

# Running the solutions

The solutions were tested using C++17. They can be compiled (on Linux) by simply running
```bash
g++ solution.cpp
```
except for day 10, part 2, which uses the [Z3 library](https://github.com/Z3Prover/z3) which can be installed (on Ubuntu) with
```bash
sudo apt install libz3-dev z3
```
and then the solution can be compiled with
```bash
g++ solution.cpp -lz3
