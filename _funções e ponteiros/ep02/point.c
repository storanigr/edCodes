#include <stdio.h>
#include <math.h>

double calc_info_retangulo(double b,double a, double *area, double *perimetro, double *diagonal){
    
    *area = b*a;
    *perimetro = 2*(b+a);
    *diagonal = sqrt((b*b)+(a*a));
}

int main() {
    double comprimento, largura, area, perimetro, diagonal;

    printf("Entre com o comprimento do retângulo: ");
    scanf("%lf", &comprimento);
    printf("Entre com a largura do retângulo: ");
    scanf("%lf", &largura);

    calc_info_retangulo(comprimento, largura, &area, &perimetro, &diagonal);
    printf("A área do retângulo é: %.2lf cm \n", area);
    printf("O perimetro do retângulo é: %.2lf cm \n", perimetro);
    printf("A diagonal do retângulo é: %.2lf cm \n", diagonal);
    
    return 0;
}