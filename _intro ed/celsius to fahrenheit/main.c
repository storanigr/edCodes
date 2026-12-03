#include <stdio.h>

int main(){
    
    float celsius,fahrenheit;

    printf("enter with the temperature in celsius: ");
    scanf("%f", &celsius);

    // celsius = (fahrenheit - 32) *5/9;
    fahrenheit = (celsius+32) * 9 / 5;
    
    printf("%.2f %.2f");

    return 0;
}