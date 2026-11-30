# Threaded Merge Sort Experiments

## Host 1: [Khoury Login]

- CPU: Intel Xeon Silver 4214R CPU @ 2.40Ghz
- Cores: 24
- Cache size (if known): L1d cache: 32K, L1i cache: 32K, L2 cache: 1024K, L3 cache: 16896K
- RAM: 156 GiB
- Storage (if known): 50G
- OS: Rocky Linux 8.10 (Green Obsidian)

### Input data

*Briefly describe how large your data set is and how you created it. Also include how long* `msort` *took to sort it.*
I decided to use the same one hundred million as in the instructions, since it was sorted in roughly 10 seconds. 
Created via: ./numbers 1 100000000 > /tmp/onehundred_mil.txt

ps aux | wc -l returns 1047

msort: ./msort /tmp/onehundred_mil.txt > /dev/null
Result: Sorting completed in 24.726683 seconds.

### Experiments

*Replace X, Y, Z with the number of threads used in each experiment set.*

#### 1 Threads

Command used to run experiment: MSORT_THREADS=1 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 24.96 seconds
2. 24.81 seconds
3. 24.94 seconds
4. 24.51 seconds

#### 2 Threads

Command used to run experiment: MSORT_THREADS=2 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 13.34 seconds
2. 13.14 seconds
3. 13.40 seconds
4. 13.28 seconds

#### 4 Threads

Command used to run experiment: MSORT_THREADS=4 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 7.60 seconds
2. 7.49 seconds
3. 7.43 seconds
4. 7.80 seconds

#### 8 Threads

Command used to run experiment: MSORT_THREADS=8 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 4.82 seconds
2. 4.78 seconds
3. 5.90 seconds
4. 5.67 seconds

#### 12 Threads

Command used to run experiment: MSORT_THREADS=12 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 4.71 seconds
2. 4.67 seconds
3. 4.88 seconds
4. 5.89 seconds

#### 16 Threads

Command used to run experiment: MSORT_THREADS=16 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 3.42 seconds
2. 3.43 seconds
3. 3.40 seconds
4. 4.00 seconds

#### 24 Threads

Command used to run experiment: MSORT_THREADS=24 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 3.57 seconds
2. 3.69 seconds
3. 3.61 seconds
4. 3.70 seconds

#### 48 Threads

Command used to run experiment: MSORT_THREADS=48 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 3.24 seconds
2. 3.34 seconds
3. 3.28 seconds
4. 3.36 seconds

---

## Host 2: [My Macbook]

- CPU: Apple M4 Pro
- Cores: 12
- Cache: L1i 192K, L1d: 128K, L2: 16384K, L1i: 128K, L1d: 64K, L2: 4096K
- RAM: 24GB
- Storage (if known): 500GB
- OS: macOS 26.5, arm64

### Input data

*Briefly describe how large your data set is and how you created it. Also include how long* `msort` *took to sort it.*
I decided to use the same one hundred million as in the instructions, since it was sorted in roughly 10 seconds. 
Created via: ./numbers 1 100000000 > /tmp/onehundred_mil.txt

ps aux | wc -l returns 649

msort: ./msort /tmp/onehundred_mil.txt > /dev/null
Result: Sorting completed in 14.924024 seconds.

### Experiments

*Replace X, Y, Z with the number of threads used in each experiment set.*

#### 1 Threads

Command used to run experiment: MSORT_THREADS=1 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 17.032324 seconds
2. 16.729898 seconds
3. 16.242569 seconds
4. 15.587470 seconds

#### 2 Threads

Command used to run experiment: MSORT_THREADS=2 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 9.266583 seconds
2. 9.014375 seconds
3. 8.690842 seconds
4. 8.223786 seconds

#### 4 Threads

Command used to run experiment: MSORT_THREADS=4 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 4.824525 seconds
2. 5.214295 seconds
3. 4.869577 seconds
4. 5.088718 seconds

#### 8 Threads

Command used to run experiment: MSORT_THREADS=8 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 3.981720 seconds
2. 3.784131 seconds
3. 3.844834 seconds
4. 4.570291 seconds

#### 12 Threads

Command used to run experiment: MSORT_THREADS=12 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 4.194623 seconds
2. 4.371977 seconds
3. 4.025994 seconds
4. 4.658844 seconds

#### 24 Threads

Command used to run experiment: MSORT_THREADS=24 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 3.871941 seconds
2. 3.920911 seconds
3. 3.802153 seconds
4. 4.093871 seconds

#### 48 Threads

Command used to run experiment: MSORT_THREADS=48 ./tmsort /tmp/onehundred_mil.txt > /dev/null;

Sorting portion timings:

1. 4.202360 seconds
2. 3.807912 seconds
3. 4.740168 seconds
4. 4.175605 seconds

---

Extra I tried: 
MSORT_THREADS=200 ./tmsort /tmp/onehundred_mil.txt > /dev/null; 

Results:
Running with 200 thread(s). Reading input.
Read 100000000 items
Array read in 6.121822 seconds, beginning sort.
Sorting completed in 3.945208 seconds.
Array printed in 4.601045 seconds.

Still at ~4 seconds, just like 8-48 threads. 

## Observations and Conclusions

*Reflect on the experiment results and the optimal number of threads for your concurrent merge sort implementation on different hosts or platforms. Try to explain why the performance stops improving or even starts deteriorating at certain thread counts.*

The best results from the Khoury server came from 24 & 48 threads (core count and double the core count), comparable to 16 threads. For my Macbook results (started faster off the bat), best looks like it came from 8 threads and 24 threads (less than total cores and double the core count). Any more did not lead to any significant performance increase, just like what I observed on the Khoury server. I think the 3.8-4.1 second spread is the best we could get for sorting one hundred million random numbers, since the extra test I tried with 200 threads also resulted in 3.9 seconds sorting time. I think the reason is that when I use gradually more threads until around the count the number of cores, I would see improvement, since that is genuine concurrency. However, if I start going much higher than the number of cores, the work is again being done in many turns with lots of waiting, which makes sense why we wouldn't see exponential improvement (and in fact we see slightly worse performance, for ex at 48 threads on my Mac) as we just increase the thread count. Also, in terms of the logic of merge sort, the final merge when all subslices were sorted is done by the first thread, so there's no room for optimizing that, which is probably abt a couple seconds. Lastly, surely the hardware matters too. Better CPU and memory contributes to faster completion times. 


