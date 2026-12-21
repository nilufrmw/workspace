#include <stdio.h>

int main(int argc, char *argv[]) {
  if(argc < 2) {
    puts("");
  }
  else {
    for(int i = 0; i < argc; ++i) {
      printf("%s ", argv[i]);
    }
    puts("");
  }
  return 0;
}