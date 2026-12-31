# Task 2: Rice Grading from a Tray Image

## Overview

A C++ program that analyses rice grain objects from a CSV file and classifies them into different categories based on their properties.

## Implementation Details

- Uses a `Grain` structure to store individual grain objects read from the CSV file.
- Reads input data from `data/RS-1041_objects.csv`. If the file is missing, the application terminates.
- Uses `std::unordered_map` for average O(1) lookup time when accessing and classifying grain objects.
- Classifies objects into categories:
  - Whole
  - Broken
  - Discoloured
  - Dust
  - Foreign
  - Cluster
  - Edge

## Build and Run

The project uses CMake with Ninja as the build system.

From the project root directory, execute:

```bash
cmake -B build -G Ninja
cmake --build build
./build/Rice-Grading-from-a-Tray-Image
```

## Results

### Program Output

```text
No.of edge: 5
No.of discoloured: 6
No.of cluster: 3
No.of dust: 8
No.of whole: 80
No.of foreign: 2
No.of broken: 21

Broken (%) = 20.7921

Longest: 9
Shortest: 0
Average: 76
```

### Result Analysis

The program identified 80 whole grains and 21 broken grains, resulting in a broken grain percentage of 20.7921%.

The sample also contains 6 discoloured objects, 8 dust particles, 2 foreign objects and 3 clusters.

Based on the broken grain percentage and the presence of impurities, the sample may not meet the required rice quality standards. The final assessment should be verified against the grading limits specified in the project requirements.
