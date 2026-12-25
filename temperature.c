float fahr_to_celsius(float fahr);
float celsius_to_fahr(float celsius);

float fahr_to_celsius(float fahr) {
  float celsius = (5.0 / 9.0) * (fahr - 32.0);
  return celsius;
}

float celsius_to_fahr(float celsius) {
  float fahr = (9.0 * celsius) / 5.0 + 32.0;
  return fahr;
}