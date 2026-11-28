(This is a template. Delete this line and fill in the sections below)
# Threaded Merge Sort Experiments


## Host 1: [Khoury Login]

- CPU: Intel Xeon Silver 4214R CPU @ 2.40Ghz
- Cores: 24
- Cache size (if known): L1d cache: 32K, L1i cache: 32K, L2 cache: 1024K, L3 cache: 16896K
- RAM: 156 GiB
- Storage (if known): 50G
- OS: Rocky Linux 8.10 (Green Obsidian)

### Input data

*Briefly describe how large your data set is and how you created it. Also include how long `msort` took to sort it.*
I decided to use the same one hundred million as in the instructions, since it was created in roughly 10 seconds. 
Created via: ./numbers 1 100000000 > /tmp/onehundred_mil.txt

ps aux | wc -l returns 1047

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

- CPU: 
- Cores: 
- Cache 
- RAM: 
- Storage (if known): 
- OS: 

### Input data

*Briefly describe how large your data set is and how you created it. Also include how long `msort` took to sort it.*
I decided to use the same one hundred million as in the instructions, since it was created in roughly 10 seconds. 
Created via: ./numbers 1 100000000 > /tmp/onehundred_mil.txt

ps aux | wc -l returns 1047

### Experiments

*Replace X, Y, Z with the number of threads used in each experiment set.*

#### 1 Threads

Command used to run experiment: 

Sorting portion timings:

1. ______ seconds
2. ______ seconds
3. ______ seconds
4. ______ seconds

#### 2 Threads

Command used to run experiment: 

Sorting portion timings:

1. ______ seconds
2. ______ seconds
3. ______ seconds
4. ______ seconds

#### 4 Threads

Command used to run experiment: 

Sorting portion timings:

1. ______ seconds
2. ______ seconds
3. ______ seconds
4. ______ seconds

#### 8 Threads

Command used to run experiment: 

Sorting portion timings:

1. ______ seconds
2. ______ seconds
3. ______ seconds
4. ______ seconds

#### 12 Threads

Command used to run experiment: 

Sorting portion timings:

1. ______ seconds
2. ______ seconds
3. ______ seconds
4. ______ seconds

#### 16 Threads

Command used to run experiment: 

Sorting portion timings:

1. ______ seconds
2. ______ seconds
3. ______ seconds
4. ______ seconds

#### 24 Threads

Command used to run experiment: 

Sorting portion timings:

1. ______ seconds
2. ______ seconds
3. ______ seconds
4. ______ seconds

#### 48 Threads

Command used to run experiment: 

Sorting portion timings:

1. ______ seconds
2. ______ seconds
3. ______ seconds
4. ______ seconds

---


## Observations and Conclusions

*Reflect on the experiment results and the optimal number of threads for your concurrent merge sort implementation on different hosts or platforms. Try to explain why the performance stops improving or even starts deteriorating at certain thread counts.*


