/** 
 * Threaded Merge Sort
 *
 * Modify this file to implement your multi-threaded version of merge sort. 
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <errno.h>

#include <assert.h>

#include "timing.h"

# include <pthread.h>

#define tty_printf(...) (isatty(1) && isatty(0) ? printf(__VA_ARGS__) : 0)

#ifndef SHUSH
#define log(...) (fprintf(stderr, __VA_ARGS__))
#else 
#define log(...)
#endif

// Adding where needed when usage is before declaration
void merge_sort_aux(long nums[], int from, int to, long target[]);
void multi_thread_ms(long nums[], int start_idx, int end_idx, long target[], int num_threads);
void merge(long nums[], int from, int mid, int to, long target[]);

/** The number of threads to be used for sorting. Default: 1 */
int thread_count = 1;

/** Threads need this struct's info since this is where it can access for merge helper.
    Each variable is the same as what merge_sort_aux takes */
typedef struct {
  long *nums; 
  int start_idx; 
  int end_idx; 
  long *target; 
  int num_threads;
} thread_struct_t;

/** Helper function for a new thread to begin sorting.
Args: void pointer, necessary syntax for pthread_create, really it is struct containing the info for the thread to sort
Returns: NULL */
void *thread_sorting_helper(void *ptr) {
  thread_struct_t *ptr_typed = ptr;
  multi_thread_ms(ptr_typed->nums, ptr_typed->start_idx, ptr_typed->end_idx, ptr_typed->target, ptr_typed->num_threads);

  return NULL;
}

/** Sort nums given >= 1 thread to use 
Args: 
  - nums: array to sort/read from
  - start_idx: of portion to sort 
  - end_idx: of portion to sort 
  - target: array to write to 
  - num_threads: the number of threads still available
Returns: void */
void multi_thread_ms(long nums[], int start_idx, int end_idx, long target[], int num_threads) {

  // base case: 0 or 1 elements
  if (end_idx - start_idx <= 1) {
    return;
  }

  // not using any extra threads (assuming it doesn't ever get run with less than 1 thread)
  if (num_threads == 1) { 
    merge_sort_aux(nums, start_idx, end_idx, target);
    return;
  }

  // set up split, running new thread on left half again, recursive call for right half 
  thread_struct_t left_side;
  int midpoint = (start_idx + end_idx) / 2;
  int left_num_threads = num_threads / 2;
  int right_num_threads = num_threads - left_num_threads;

  left_side.nums = target;
  left_side.start_idx = start_idx; 
  left_side.end_idx = midpoint;
  left_side.target = nums;
  left_side.num_threads = left_num_threads;

  // create new thread:
  pthread_t left_thread;
  int pthread_create_result = pthread_create(&left_thread, NULL, thread_sorting_helper, &left_side);
  assert(pthread_create_result == 0);

  // recursive call for right side (importantly need to swap target and nums or else bug!): 
  multi_thread_ms(target, midpoint, end_idx, nums, right_num_threads); // if enough threads left, this could split its left side too

  int pthread_join_result = pthread_join(left_thread, NULL);
  assert(pthread_join_result == 0);

  // now merge 
  merge(nums, start_idx, midpoint, end_idx, target);
}

/**
 * Print the given array of longs, an element per line.
 */
void print_long_array(const long *array, int count) {
  for (int i = 0; i < count; ++i) {
    printf("%ld\n", array[i]);
  }
}

/**
 * Merge two slices of nums into the corresponding portion of target.
 */
void merge(long nums[], int from, int mid, int to, long target[]) {
  int left = from;
  int right = mid;

  int i = from;
  for (; i < to && left < mid && right < to; i++) {
    if (nums[left] <= nums[right]) {
      target[i] = nums[left];
      left++;
    }
    else {
      target[i] = nums[right];
      right++;
    }
  }
  if (left < mid) {
    memmove(&target[i], &nums[left], (mid - left) * sizeof(long));
  }
  else if (right < to) {
    memmove(&target[i], &nums[right], (to - right) * sizeof(long));
  }
}


/**
 * Sort the given slice of nums into target.
 *
 * Warning: nums gets overwritten.
 */
void merge_sort_aux(long nums[], int from, int to, long target[]) {
  if (to - from <= 1) {
    return;
  }

  int mid = (from + to) / 2;

  merge_sort_aux(target, from, mid, nums);
  merge_sort_aux(target, mid, to, nums);
  merge(nums, from, mid, to, target);
}


/**
 * Sort the given array and return the sorted version.
 *
 * The result is malloc'd so it is the caller's responsibility to free it.
 *
 * Warning: The source array gets overwritten.
 * 
 * Args:
 * - nums: array to sort
 * - count: number of elements in the array
 * Returns: pointer to the sorted array
 */
long *merge_sort(long nums[], int count) {
  long *result = calloc(count, sizeof(long));
  assert(result != NULL);

  memmove(result, nums, count * sizeof(long));

  // use new helper instead
  multi_thread_ms(nums, 0, count, result, thread_count);

  return result;
}

/**
 * Based on command line arguments, allocate and populate an input and a 
 * helper array.
 *
 * Returns the number of elements in the array.
 */
int allocate_load_array(int argc, char **argv, long **array) {
  const char *path = argc > 1 ? argv[1] : "-";

  FILE *input = NULL;
  if (strcmp(path, "-") == 0) 
    input = stdin;
  else
    input = fopen(path, "r");

  if (input == NULL) {
    fprintf(stdin, "Error opening file %s: %s", path, strerror(errno));
    exit(1);
  }

  size_t count;
  assert(1 == fscanf(input, "%zu", &count));

  *array = calloc(count, sizeof(long));
  assert(*array != NULL);

  long element;
  size_t i = 0;
  while (i < count && fscanf(input, "%ld", &element) != EOF)  {
    (*array)[i++] = element;
  }

  log("Read %zu items\n", i);

  return count;
}

int main(int argc, char **argv) {
  stopwatch_t timer;

  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    fprintf(
        stderr, 
        "Usage: %s <filename>\n\n"
        "The first line of the file should be a count followed by that many lines containing\n"
        "a single decimal integer.\n",
        argv[0]);
    return 1;
  }


  // get the number of threads from the environment variable SORT_THREADS
  if (getenv("MSORT_THREADS") != NULL)
    thread_count = atoi(getenv("MSORT_THREADS"));

  log("Running with %d thread(s). Reading input.\n", thread_count);

  // Read the input
  start_timer(&timer);
  long *array = NULL;
  int count = allocate_load_array(argc, argv, &array);
  stop_timer(&timer);

  log("Array read in %f seconds, beginning sort.\n", 
      time_in_secs(&timer));
 
  // Sort the array
  start_timer(&timer);
  long *result = merge_sort(array, count);
  stop_timer(&timer);
  
  log("Sorting completed in %f seconds.\n", time_in_secs(&timer));

  // Print the result
  start_timer(&timer);
  print_long_array(result, count);
  stop_timer(&timer);
  
  log("Array printed in %f seconds.\n", time_in_secs(&timer));

  free(array);
  free(result);

  return 0;
}
