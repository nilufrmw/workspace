int add(int a, int b) {
  return a + b;
}

int main(void) {
  int sum = add(3, 4);
  return sum;
}

/*
RISC V ABI
arguments: a0 - a7
return value: a0
return address: ra / x1
*/