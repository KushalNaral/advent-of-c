#include <stdio.h>
#include <stdlib.h>

#include "file_utils.h"

typedef struct {
  int number;
  size_t frequency;
} Frequency;

int count_frequencies(const int *numbers, size_t count, Frequency **frequencies,
                      size_t *frequency_count);

int sort_frequencies_desc(Frequency **frequencies, size_t *frequency_count);
int sort_frequencies_asc(Frequency **frequencies, size_t *frequency_count);

int main(void) {
  char *filePath = "./input.txt";

  int *numbers = NULL;
  size_t count = 0;
  int errcode = 0;

  if ((errcode = file_load_numbers(filePath, &numbers, &count)) != 0) {
    fprintf(stderr, "error loading file: %s\n", filePath);
    return 1;
  }

  if (count == 0) {
    return 0;
  }

  size_t frequency_count = 0;
  Frequency *frequencies = NULL;

  if (count_frequencies(numbers, count, &frequencies, &frequency_count) != 0) {
    return -1;
  }

  sort_frequencies_desc(&frequencies, &frequency_count);

  int maxProduct = 1;

  for (size_t i = 0; i < frequency_count; i++) {
    if (i < 3) {
      maxProduct *= frequencies[i].number;
    }
  }

  printf("%d\n", maxProduct);

  int minProduct = 1;
  sort_frequencies_asc(&frequencies, &frequency_count);

  for (size_t i = 0; i < frequency_count; i++) {
    if (i < 3) {
      minProduct *= frequencies[i].number;
    }
  }

  printf("%d\n", minProduct);

  free(numbers);
  free(frequencies);
  return 0;
}

int count_frequencies(const int *numbers, size_t count, Frequency **frequencies,
                      size_t *frequency_count) {

  *frequencies = malloc(count * sizeof(**frequencies));
  *frequency_count = 0;

  if (*frequencies == NULL) {
    return -1;
  }

  for (size_t i = 0; i < count; i++) {

    int found = 0;

    for (size_t j = 0; j < *frequency_count; j++) {
      if (numbers[i] == (*frequencies)[j].number) {
        (*frequencies)[j].frequency++;
        found = 1;
        break;
      }
    }

    if (!found) {
      (*frequencies)[*frequency_count].number = numbers[i];
      (*frequencies)[*frequency_count].frequency = 1;
      (*frequency_count)++;
    }
  }

  return 0;
}

int sort_frequencies_desc(Frequency **frequencies, size_t *frequency_count) {

  if (frequencies == NULL || frequency_count == NULL) {
    return -1;
  }

  for (size_t i = 0; i < *frequency_count; i++) {
    size_t maxIndex = i;
    for (size_t j = i + 1; j < *frequency_count; j++) {

      if ((*frequencies)[j].frequency > (*frequencies)[maxIndex].frequency) {
        maxIndex = j;
      }
    }
    Frequency temp = (*frequencies)[i];
    (*frequencies)[i] = (*frequencies)[maxIndex];
    (*frequencies)[maxIndex] = temp;
  }

  return 0;
}

int sort_frequencies_asc(Frequency **frequencies, size_t *frequency_count) {
  if (frequencies == NULL || frequency_count == NULL) {
    return -1;
  }

  for (size_t i = 0; i < *frequency_count; i++) {
    size_t minIndex = i;
    for (size_t j = i + 1; j < *frequency_count; j++) {

      if ((*frequencies)[j].frequency < (*frequencies)[minIndex].frequency) {
        minIndex = j;
      }
    }
    Frequency temp = (*frequencies)[i];
    (*frequencies)[i] = (*frequencies)[minIndex];
    (*frequencies)[minIndex] = temp;
  }

  return 0;
}
