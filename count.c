int strlen(char *s) {
  int len = 0;
  while(*s++) {
    len++;
  }
  return len;
}

int cnt_nempty(char *words[]) {
  int n = sizeof(words) / sizeof(words[0]);
  int cnt = 0;
  for(int i = 0; i < n; ++i) {
    int len = strlen(words[i]);
    if(len != 0) cnt++;
  }
  return cnt;
}