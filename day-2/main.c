#include "file_utils.h"
#include <stdio.h>

int main() {

  char *roadPath = "./road.txt";
  char *inputPath = "./sample-input.txt";
  // char *inputPath = "./input.txt";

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

  printf("samele input: %s\n", input);

  size_t cIdx = 1;
  size_t iIdx = 0;

  size_t steps = 0;

  while (1) {

    char inputChar = input[iIdx];
    char roadChar = content[cIdx];

    printf("\ninput index: %ld\nsteps: %ld\ninputLength: %ld\ncurrentInput: "
           "%c\ncurrentRoad: %c\n",
           iIdx, steps, inputLength, inputChar, roadChar);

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

  printf("%ld\n", steps);

  return 0;
}
