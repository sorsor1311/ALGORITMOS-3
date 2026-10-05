#include <iostream>
#include "PolF1.cpp"
#include "PolF2.cpp"
#include "PolF3.cpp"
using namespace std;

int main()
{
    PolF1 A = crearPolF1("A");
    insertarTermino(A, 1, 3);
    insertarTermino(A, 2, 0);

    PolF2 B = crearPolF2("B");
    insertarTermino(B, 2, 5);
    insertarTermino(B, 1, 1);

    Termino *C = nullptr;
    C = insertarTermino(C, 1, 1);
    C = insertarTermino(C, 1, 0);

    separador("POLINOMIOS ORIGINALES");
    pintarPolinomio(A);
    pintarPolinomio(B);
    pintarPolinomio("C", C);

    separador("1. PolF2::sumar(PolF3)  ->  B + C");
    PolF1 suma = sumar(B, C);
    cout << "B + C = ";
    imprimirPolinomio(suma);

    separador("2. PolF2::multiplicar(PolF1)  ->  B * A");
    Termino *producto = multiplicar(B, A);
    cout << "B * A = ";
    imprimirPolinomio(producto);

    separador("3. PolF1::dividir(PolF3)  ->  A / C");
    PolF2 cociente = dividir(A, C);
    cout << "A / C = ";
    imprimirPolinomio(cociente);

    separador("4. PolF3::sonIguales(PolF2)  ->  C == B ?");
    if (sonIguales(C, B))
        cout << "C y B son iguales" << endl;
    else
        cout << "C y B son diferentes" << endl;

    PolF2 copiaC = copia(C);
    if (sonIguales(C, copiaC))
        cout << "C y la copia de C son iguales" << endl;
    else
        cout << "C y la copia de C son diferentes" << endl;

    separador("5. PolF3::copia()  ->  copia de C");
    pintarPolinomio(copiaC);

    destruirPolinomio(A);
    destruirPolinomio(B);
    destruirPolinomio(C);
    destruirPolinomio(suma);
    destruirPolinomio(producto);
    destruirPolinomio(cociente);
    destruirPolinomio(copiaC);
    return 0;
}