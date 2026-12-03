#include <stdio.h>
#include <math.h>

void calc_info_retangulo(float b, float h, double *a, double *p, double *d){
    *a = b*h;
    *p = 2*(b+h);
    *d = sqrt((b*b)+(h*h)); 
}

int main(){
    double d, a, p, b, h;
    printf("Digite a base do retângulo: ");
    scanf("%lf", &b);
    printf("Digite a altura do retângulo: ");
    scanf("%lf", &h);

    calc_info_retangulo(b, h, &a, &p, &d);
    printf("\n===== Propriedades do Retângulo =====\n");
    printf("Área: %.2lf\n", a);
    printf("Perímetro: %.2lf\n", p);
    printf("Diagonal: %.2lf\n", d);

    return 0;
}