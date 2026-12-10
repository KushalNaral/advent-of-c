#include "file_utils.h"
#include <stdio.h>

// takes a pointer and reorders the input so we have the longest case scenario
// for the traversal
void reorder_input(char **inputText, size_t *inputLength);
int get_scheme_index(char *input);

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

  reorder_input(&input, &inputLength);

  size_t cIdx = 1;
  size_t iIdx = 0;

  size_t steps = 0;

  while (1) {

    char inputChar = input[iIdx];
    char roadChar = content[cIdx];

    // printf("\ninput index: %ld\nsteps: %ld\ninputLength: %ld\ncurrentInput: "
    //        "%c\ncurrentRoad: %c\n",
    //        iIdx, steps, inputLength, inputChar, roadChar);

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

  // printf("%ld\n", steps);

  return 0;
}

void reorder_input(char **inputText, size_t *inputLength) {

  // char *result = "";

  // initial idea just give an index to the initialScheme and then we loop such
  // that the next index creates a big gap? like we match against the input and
  // then build the input again?

  size_t sIdx = 0;
  printf("inputLength : %ln", inputLength);
  printf("inputText : %s", *inputText);

  while (1) {

    char schemeInput = (*inputText)[sIdx];
    char nextInput = (*inputText)[sIdx + 1];

    if (schemeInput == '\0' || schemeInput == '\n' || nextInput == '\0' ||
        nextInput == '\n' || sIdx >= 6) {
      break;
    }

    int schemeIndex = get_scheme_index(&schemeInput);

    printf("scheme index: %d\n", schemeIndex);
    ++sIdx;
  }
}

int get_scheme_index(char *input) {

  char *initialScheme = "roygbv";
  printf("inital scheme: %s", initialScheme);
  printf("char is as such %c\n", *input);
  return 0;
}
