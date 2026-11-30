(This is a template. Delete this line and fill in the sections below)
# Threaded Merge Sort Experiments


## Host 1: Khoury Login

- CPU: Intel Xeon Silver 4214R @ 2.40 GHz
- Cores: 24 virtual CPU cores
- Cache size: L1: 32 KB (data and instruction each),
  L2: 1024 KB, L3: 16896 KB
- RAM: 156 GiB
- Storage: 3.0 TB shared NFS storage
- OS: Rocky Linux 8.10 (Green Obsidian)

### Input data

I generated 100,000,000 random integers using the provided numbers script:

`./numbers 1 100000000 > "$INPUT"`

The original single-threaded merge sort took 24.936906 seconds to sort the dataset.

### Experiments

#### 1 Thread

Command used to run experiment: `MSORT_THREADS=1 ./tmsort "$INPUT" > /dev/null`

Process count: 1068

Sorting portion timings:

1. 25.123177 seconds
2. 24.962845 seconds
3. 24.735346 seconds
4. 24.798098 seconds

Average: 24.904867 seconds

#### 2 Threads

Command used to run experiment: `MSORT_THREADS=2 ./tmsort "$INPUT" > /dev/null`

Process count: 1093

Sorting portion timings:

1. 13.357379 seconds
2. 13.280476 seconds
3. 13.127487 seconds
4. 13.019408 seconds

Average: 13.196188 seconds

#### 4 Threads

Command used to run experiment: `MSORT_THREADS=4 ./tmsort "$INPUT" > /dev/null`

Process count: 1090

Sorting portion timings:

1. 7.587977 seconds
2. 7.542426 seconds
3. 7.529929 seconds
4. 7.558686 seconds

Average: 7.554755 seconds

#### 8 Threads

Command used to run experiment: `MSORT_THREADS=8 ./tmsort "$INPUT" > /dev/null`

Process count: 1090

Sorting portion timings:

1. 4.755523 seconds
2. 4.735199 seconds
3. 4.762260 seconds
4. 4.790942 seconds

Average: 4.760981 seconds

#### 16 Threads

Command used to run experiment: `MSORT_THREADS=16 ./tmsort "$INPUT" > /dev/null`

Process count: 1071

Sorting portion timings:

1. 3.920041 seconds
2. 3.979144 seconds
3. 3.938576 seconds
4. 3.446307 seconds

Average: 3.821017 seconds

#### 24 Threads

Command used to run experiment: `MSORT_THREADS=24 ./tmsort "$INPUT" > /dev/null`

Process count: 1069

Sorting portion timings:

1. 3.582264 seconds
2. 3.660551 seconds
3. 3.382177 seconds
4. 3.558812 seconds

Average: 3.545951 seconds

#### 48 Threads

Command used to run experiment: `MSORT_THREADS=48 ./tmsort "$INPUT" > /dev/null`

Process count: 1075

Sorting portion timings:

1. 3.276526 seconds
2. 3.165995 seconds
3. 3.215509 seconds
4. 3.293314 seconds

Average: 3.237836 seconds

#### 96 Threads

Command used to run experiment: `MSORT_THREADS=96 ./tmsort "$INPUT" > /dev/null`

Process count: 1063

Sorting portion timings:

1. 3.145754 seconds
2. 3.221266 seconds
3. 3.228595 seconds
4. 3.087912 seconds

Average: 3.170882 seconds

## Host 2: MacBook Air

- CPU: Apple M4
- Cores: 10 (4 performance cores and 6 efficiency cores)
- Cache size: Unknown
- RAM: 16 GB
- Storage: 460 GiB
- OS: macOS 26.6.2

### Input data

I generated 100,000,000 random integers using the provided numbers script:

`./numbers 1 100000000 > input.txt`

The original single-threaded merge sort took 14.944596 seconds to sort the dataset.

### Experiments

#### 1 Thread

Command used to run experiment: `MSORT_THREADS=1 ./tmsort input.txt > /dev/null`

Process count: 452

Sorting portion timings:

1. 14.664622 seconds
2. 14.896737 seconds
3. 14.777649 seconds
4. 16.388108 seconds

Average: 15.181779 seconds

#### 2 Threads

Command used to run experiment: `MSORT_THREADS=2 ./tmsort input.txt > /dev/null`

Process count: 459

Sorting portion timings:

1. 7.778299 seconds
2. 7.746802 seconds
3. 7.763848 seconds
4. 7.918105 seconds

Average: 7.801764 seconds

#### 4 Threads

Command used to run experiment: `MSORT_THREADS=4 ./tmsort input.txt > /dev/null`

Process count: 461

Sorting portion timings:

1. 4.943183 seconds
2. 4.523037 seconds
3. 4.585314 seconds
4. 4.692578 seconds

Average: 4.686028 seconds

#### 8 Threads

Command used to run experiment: `MSORT_THREADS=8 ./tmsort input.txt > /dev/null`

Process count: 465

Sorting portion timings:

1. 3.101130 seconds
2. 3.152079 seconds
3. 3.523686 seconds
4. 3.281819 seconds

Average: 3.264679 seconds

#### 10 Threads

Command used to run experiment: `MSORT_THREADS=10 ./tmsort input.txt > /dev/null`

Process count: 464

Sorting portion timings:

1. 3.365625 seconds
2. 3.137477 seconds
3. 3.579814 seconds
4. 3.164320 seconds

Average: 3.311809 seconds

#### 20 Threads

Command used to run experiment: `MSORT_THREADS=20 ./tmsort input.txt > /dev/null`

Process count: 464

Sorting portion timings:

1. 3.018778 seconds
2. 2.895449 seconds
3. 2.862074 seconds
4. 3.101662 seconds

Average: 2.969491 seconds

#### 40 Threads

Command used to run experiment: `MSORT_THREADS=40 ./tmsort input.txt > /dev/null`

Process count: 465

Sorting portion timings:

1. 2.976548 seconds
2. 2.944147 seconds
3. 3.625527 seconds
4. 3.060403 seconds

Average: 3.151656 seconds


## Observations and Conclusions

On both machines, increasing the number of threads significantly reduced the sorting time at first. On Khoury Login, the average sorting time decreased from 24.90 seconds with one thread to 3.17 seconds with 96 threads, resulting in a speedup of approximately 7.85 times. However, the improvement between 48 and 96 threads was only about 2%, showing that performance was beginning to level off.

On my MacBook Air, the fastest performance occurred with 20 threads, with an average sorting time of 2.97 seconds compared to 15.18 seconds with one thread. Increasing the thread count to 40 increased the average sorting time to 3.15 seconds.

The fastest thread counts exceeded the number of available CPU cores on both machines. However, adding more threads eventually provided diminishing returns because threads compete for CPU resources and memory bandwidth. Thread creation, scheduling, and synchronization also introduce overhead. Additionally, the final merging steps must wait for the smaller sections to finish sorting, which limits the overall speedup.


