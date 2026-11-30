/**
 * Threaded Merge Sort
 *
 * Sorts an array using multiple POSIX threads.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <assert.h>
#include <pthread.h>

#include "timing.h"

#ifndef SHUSH
#define log(...) (fprintf(stderr, __VA_ARGS__))
#else
#define log(...)
#endif

/** Number of threads to use, including the main thread. */
int thread_count = 1;

/** Arguments passed to a sorting thread. */
typedef struct {
  long *nums;
  int from;
  int to;
  long *target;
  int threads;
} SortArgs;

/** Print each element of the array on a separate line. */
void print_long_array(const long *array, int count) {
  for (int i = 0; i < count; ++i) {
    printf("%ld\n", array[i]);
  }
}

/** Merge two sorted sections into the target array. */
void merge(long nums[], int from, int mid, int to,
            long target[]) {
  int left = from;
  int right = mid;
  int i = from;

  for (; i < to && left < mid && right < to; i++) {
    if (nums[left] <= nums[right]) {
      target[i] = nums[left];
      left++;
    } else {
      target[i] = nums[right];
      right++;
    }
  }

  if (left < mid) {
    memmove(&target[i], &nums[left],
            (mid - left) * sizeof(long));
  } else if (right < to) {
    memmove(&target[i], &nums[right],
            (to - right) * sizeof(long));
  }
}

/** Function declaration for recursive merge sort. */
void merge_sort_aux(long nums[], int from, int to,
                    long target[], int threads);

/** Sort the section assigned to a worker thread. */
void *sort_worker(void *arg) {
  SortArgs *args = arg;

  merge_sort_aux(args->nums, args->from, args->to,
                  args->target, args->threads);

  return NULL;
}

/**
 * Sort a section of nums into target.
 * The thread budget includes the calling thread.
 * Each worker accesses a separate section of the arrays.
 */
void merge_sort_aux(long nums[], int from, int to,
                    long target[], int threads) {
  if (to - from <= 1) {
    return;
  }

  int mid = from + (to - from) / 2;

  if (threads <= 1) {
    merge_sort_aux(target, from, mid, nums, 1);
    merge_sort_aux(target, mid, to, nums, 1);
  } else {
    int left_threads = threads / 2;
    int right_threads = threads - left_threads;

    SortArgs left = {
      target, from, mid, nums, left_threads
    };

    pthread_t worker;

    // Create a worker to sort the left half.
    if (pthread_create(&worker, NULL,
                        sort_worker, &left) != 0) {
      fprintf(stderr, "Could not create thread.\n");
      exit(EXIT_FAILURE);
    }

    // The current thread sorts the right half.
    merge_sort_aux(target, mid, to, nums, right_threads);

    // Wait for the left half before merging.
    if (pthread_join(worker, NULL) != 0) {
      fprintf(stderr, "Could not join thread.\n");
      exit(EXIT_FAILURE);
    }
  }

  merge(nums, from, mid, to, target);
}

/**
 * Sort the given array and return the sorted result.
 * The caller is responsible for freeing the result.
 */
long *merge_sort(long nums[], int count) {
  long *result = calloc(count, sizeof(long));
  assert(result != NULL);

  memmove(result, nums, count * sizeof(long));

  int threads = thread_count;

  if (threads > count) {
    threads = count;
  }

  merge_sort_aux(nums, 0, count, result, threads);

  return result;
}

/** Read the input file and return the number of elements. */
int allocate_load_array(int argc, char **argv, long **array) {
  const char *path = argc > 1 ? argv[1] : "-";

  FILE *input = NULL;

  if (strcmp(path, "-") == 0) {
    input = stdin;
  } else {
    input = fopen(path, "r");
  }

  if (input == NULL) {
    fprintf(stderr, "Error opening file %s: %s\n",
            path, strerror(errno));
    exit(EXIT_FAILURE);
  }

  size_t count;
  assert(1 == fscanf(input, "%zu", &count));

  *array = calloc(count, sizeof(long));
  assert(*array != NULL);

  long element;
  size_t i = 0;

  while (i < count && fscanf(input, "%ld", &element) == 1) {
    (*array)[i++] = element;
  }

  log("Read %zu items\n", i);

  if (input != stdin) {
    fclose(input);
  }

  return count;
}

int main(int argc, char **argv) {
  stopwatch_t timer;

  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    fprintf(stderr,
            "Usage: %s <filename>\n\n"
            "The first line of the file should be a count "
            "followed by that many integers.\n",
            argv[0]);
    return 1;
  }

  // Read the requested number of threads.
  if (getenv("MSORT_THREADS") != NULL) {
    thread_count = atoi(getenv("MSORT_THREADS"));
  }

  if (thread_count < 1) {
    thread_count = 1;
  }

  log("Running with %d thread(s). Reading input.\n",
      thread_count);

  // Read the input.
  start_timer(&timer);

  long *array = NULL;
  int count = allocate_load_array(argc, argv, &array);

  stop_timer(&timer);

  log("Array read in %f seconds, beginning sort.\n",
      time_in_secs(&timer));

  // Sort the array.
  start_timer(&timer);

  long *result = merge_sort(array, count);

  stop_timer(&timer);

  log("Sorting completed in %f seconds.\n",
      time_in_secs(&timer));

  // Print the sorted result.
  start_timer(&timer);

  print_long_array(result, count);

  stop_timer(&timer);

  log("Array printed in %f seconds.\n",
      time_in_secs(&timer));

  free(array);
  free(result);

  return 0;
}
