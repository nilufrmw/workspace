int getword(char *word, int lim) {
  int c;
  while(isspace(c = getch()))
    ;
  if(c != EOF)
    *w++ = c;
  if(!isalpha(c)) {
    *w = '\0';
    return 0;
  }
  for( ; --lim > 0; w++)
    if(!isalnum(*w = getch())) {
      ungetch(*w);
    }
  *w = '\0';
  return word[0];
}