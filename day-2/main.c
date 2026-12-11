#include "file_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// takes a pointer and reorders the input so we have the longest case scenario
// for the traversal
void reorder_input(char *inputText, size_t *inputLength);
void swap(int *a, int *b);

void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

int main() {

  char *roadPath = "./road.txt";
  // char *inputPath = "./sample-input.txt";
  char *inputPath = "./input.txt";

  char *content = NULL;
  char *input = NULL;

  size_t roadLength = 0;
  size_t inputLength = 0;

  if (file_load(roadPath, &content, &roadLength) != 0) {
    fprintf(stderr, "error reading file: %s\n", roadPath);
    return -1;
  }

  if (file_load(inputPath, &input, &inputLength) != 0) {
    fprintf(stderr, "error reading file: %s\n", inputPath);
    return -1;
  }

  reorder_input(input, &inputLength);

  size_t cIdx = 1;
  size_t iIdx = 0;

  size_t steps = 0;

  while (1) {

    char inputChar = input[iIdx];
    char roadChar = content[cIdx];

    if ((inputChar == '\0' || inputChar == '\n' || roadChar == '\n' ||
         roadChar == '\0')) {
      break;
    }

    if (inputChar == roadChar) {
      ++iIdx;
      ++cIdx;
      ++steps;
      continue;
    }
    ++cIdx;
    ++steps;
  }

  printf("\n%ld\n", steps);

  return 0;
}

void reorder_input(char *inputText, size_t *inputLength) {

  // char *result = "";
  // char *default_ordering = "roygbv";

  int *numberizedStrings = malloc(*inputLength * sizeof(int));
  char *result = malloc((*inputLength + 1) * sizeof(char));
  if (result == NULL) {
    return;
  }

  // r    o    y    g    b    v
  // 0    1    2    3    4    5
  //
  // initial idea just give an index to the initialScheme and then we loop
  // such
  // that the next index creates a big gap? like we match against the input
  // and
  // then build the input again?
  // lmao the answer was so simple that what  initially thoguth
  // initialy i was doing such in my paper
  // roygbv
  // 012345
  // r index = 0
  // closest index = 0 ( since r is the closest )
  //
  // rybryb
  // 024024
  //
  // r + 1 = 2
  //
  // so we search for a value that is closest to r index and if that exists we
  // swap (r+1) with the index of closest to r lets say if we dont find a
  // closest to r ie index 0, we go for closest index  = closest index + 1 = 1
  // so we search for this again and we do this till we have the closest index
  //
  // lets say if we have r+1 = the closest index we just move our step ahead
  // so in here we have
  //
  // rybryb
  //
  // we are on r
  // curr_index = 0
  // next_index = 1 ( value 2 )
  // so 0 gives the max path so we find 0 we found it at 3rd index of the string
  // so we swap index 1 and index 3 as such
  //
  // rrbyyb
  // effectively making
  // 004224
  //
  // so we increment the index as such we need to increment by 2 so we already
  // skip the fixed set curr_index = 2 (value 4 ) next_index = 3 (value 2 ) so
  // for 4 the closest is 4 at index 5 so we swap index 4 with index 5 as such
  //
  // rrbbyy
  // 002244
  //
  // now we increment the index by 2 again as such
  // curr_index = 4 (value 4)
  // next_index = 5 (value 4)
  //
  // since value of curr and next index is the same = 4 we again skip this and
  // increment by 2 but the input length ends so the reorder is complete
  //
  // rybryb
  // 024024
  //
  //
  // vrvbvg
  // 505453
  //
  // 055453
  // 055453
  // 055543
  // rvvvbg
  //
  //
  // groovyyoyo
  // 3011522121
  //
  // roygbvroygbvroygbv
  //
  // 	vrvbvg
  // 505453
  // 055453
  // 055543
  // but the actual solution was just a simple bubblesort done twice
  // so initially we start on the r step right so we need the first step to be a
  // r to be the furthest away basically we start the step with 0, then we find
  // other 0's and then swap the indexes then we go in the desc order as the
  // farthest from 0 is 5 so we do this 0indexes,5indexes,4indexes and so on
  // example
  // roygbvroygbvroygbv
  // 012345012345012345
  // 002345112345012345
  // 000345112345212345
  // 000555444333222111
  // rrrvvvbbbgggyyyooo
  // so damn simple lmao
  //
  size_t len = 0;

  // Initially transforming into numbers
  for (size_t i = 0; i < *inputLength; ++i) {
    if (inputText[i] == 'r') {
      numberizedStrings[len++] = 0;
    } else if (inputText[i] == 'o') {
      numberizedStrings[len++] = 1;
    } else if (inputText[i] == 'y') {
      numberizedStrings[len++] = 2;
    } else if (inputText[i] == 'g') {
      numberizedStrings[len++] = 3;
    } else if (inputText[i] == 'b') {
      numberizedStrings[len++] = 4;
    } else if (inputText[i] == 'v') {
      numberizedStrings[len++] = 5;
    }
  }

  *inputLength = len;

  // initially lets order it so that the 0 is at the start of the series
  // then we go into down from the 5

  for (size_t i = 0; i < *inputLength; ++i) {
    for (size_t j = i + 1; j < *inputLength; ++j) {
      if ((numberizedStrings[i] != 0) && (numberizedStrings[j] == 0)) {
        swap(&numberizedStrings[i], &numberizedStrings[j]);
      }
    }
  }

  for (size_t i = 0; i < *inputLength; ++i) {
    if (numberizedStrings[i] == 0) {
      continue;
    }
    for (size_t j = i + 1; j < *inputLength; ++j) {
      if (numberizedStrings[i] < numberizedStrings[j]) {
        swap(&numberizedStrings[i], &numberizedStrings[j]);
      }
    }
  }

  size_t pos = 0;

  for (size_t i = 0; i < *inputLength; ++i) {
    if (numberizedStrings[i] == 0) {
      result[pos++] = 'r';
    } else if (numberizedStrings[i] == 1) {
      result[pos++] = 'o';
    } else if (numberizedStrings[i] == 2) {
      result[pos++] = 'y';
    } else if (numberizedStrings[i] == 3) {
      result[pos++] = 'g';
    } else if (numberizedStrings[i] == 4) {
      result[pos++] = 'b';
    } else if (numberizedStrings[i] == 5) {
      result[pos++] = 'v';
    }
  }
  result[pos] = '\0';

  memcpy(inputText, result, *inputLength + 1);

  free(numberizedStrings);
  free(result);
}
