#ifndef POLF1_CPP
#define POLF1_CPP

#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
using namespace std;

struct PolF1
{
    string nombre;
    int n;
    int *vec;
};

PolF1 crearPolF1(string nombre)
{
    PolF1 p;
    p.nombre = nombre;
    p.n = 1;
    p.vec = new int[1];
    p.vec[0] = -1;
    return p;
}

bool redimensionar(PolF1 &p, int x)
{
    if (x == 0)
        return false;
    if (x < 0 && p.n + x < p.vec[0] + 2)
        return false;

    int nuevoN = p.n + x;
    int *aux = new int[nuevoN];
    for (int i = 0; i < nuevoN; i++)
        aux[i] = 0;

    int copiar = p.n;
    if (nuevoN < copiar)
        copiar = nuevoN;
    for (int i = 0; i < copiar; i++)
        aux[i] = p.vec[i];

    delete[] p.vec;
    p.vec = aux;
    p.n = nuevoN;
    return true;
}

void ajustarPolinomio(PolF1 &p)
{
    if (p.vec[0] >= 0 && p.vec[1] == 0)
    {
        int finViejo = p.vec[0] + 2;
        int cont = 0;
        int i = 1;
        while (i < finViejo && p.vec[i] == 0)
        {
            cont++;
            i++;
        }
        for (int j = i; j < finViejo; j++)
            p.vec[j - cont] = p.vec[j];
        p.vec[0] = p.vec[0] - cont;
        for (int j = p.vec[0] + 2; j < finViejo; j++)
            p.vec[j] = 0;
    }
}

void insertarTermino(PolF1 &p, int coef, int exp)
{
    if (coef == 0 || exp < 0)
        return;

    if (exp > p.vec[0])
    {
        int *aux = new int[exp + 2];
        for (int i = 0; i < exp + 2; i++)
            aux[i] = 0;
        for (int i = 1; i < p.vec[0] + 2; i++)
            aux[i + exp - p.vec[0]] = p.vec[i];
        aux[0] = exp;
        aux[1] = coef;
        delete[] p.vec;
        p.vec = aux;
        p.n = exp + 2;
    }
    else
    {
        int pos = p.vec[0] + 1 - exp;
        p.vec[pos] = p.vec[pos] + coef;
        ajustarPolinomio(p);
    }
}

void imprimirPolinomio(const PolF1 &p)
{
    if (p.vec[0] == -1)
    {
        cout << "0" << endl;
        return;
    }
    bool primero = true;
    for (int i = 1; i < p.vec[0] + 2; i++)
    {
        int coef = p.vec[i];
        int exp = p.vec[0] + 1 - i;
        if (coef == 0)
            continue;

        if (primero)
        {
            if (coef < 0)
                cout << "-";
            primero = false;
        }
        else
        {
            if (coef < 0)
                cout << " - ";
            else
                cout << " + ";
        }

        int absCoef = abs(coef);
        if (exp == 0 || absCoef != 1)
            cout << absCoef;
        if (exp == 1)
            cout << "x";
        else if (exp > 1)
            cout << "x^" << exp;
    }
    cout << endl;
}

void pintarPolinomio(const PolF1 &p)
{
    cout << p.nombre << " = ";
    imprimirPolinomio(p);
    cout << endl;

    for (int ini = 0; ini < p.n; ini += 10)
    {
        int fin = ini + 10;
        if (fin > p.n)
            fin = p.n;

        cout << left << setw(7) << "pos" << right;
        for (int j = ini; j < fin; j++)
            cout << setw(7) << (j + 1);
        cout << endl;

        cout << string(7, ' ');
        for (int j = ini; j < fin; j++)
            cout << "+------";
        cout << "+" << endl;

        cout << left << setw(7) << "vec" << right;
        for (int j = ini; j < fin; j++)
            cout << "|" << setw(6) << p.vec[j];
        cout << "|" << endl;

        cout << string(7, ' ');
        for (int j = ini; j < fin; j++)
            cout << "+------";
        cout << "+" << endl;

        cout << left << setw(7) << "expo" << right;
        for (int j = ini; j < fin; j++)
        {
            if (j == 0)
                cout << setw(7) << "grado";
            else if (p.vec[0] + 1 - j >= 0)
                cout << setw(7) << (p.vec[0] + 1 - j);
            else
                cout << setw(7) << "";
        }
        cout << endl;
    }
}

int destruirPolinomio(PolF1 &p)
{
    int contador = 0;
    for (int i = 1; i < p.vec[0] + 2; i++)
    {
        if (p.vec[i] != 0)
            contador++;
    }
    delete[] p.vec;
    p.vec = nullptr;
    p.n = 0;
    return contador;
}

PolF1 sumarPolinomios(const PolF1 &p1, const PolF1 &p2)
{
    PolF1 resultado = crearPolF1("R");
    for (int i = 1; i < p1.vec[0] + 2; i++)
        insertarTermino(resultado, p1.vec[i], p1.vec[0] + 1 - i);
    for (int i = 1; i < p2.vec[0] + 2; i++)
        insertarTermino(resultado, p2.vec[i], p2.vec[0] + 1 - i);
    return resultado;
}

PolF1 multiplicarPolinomios(const PolF1 &p1, const PolF1 &p2)
{
    PolF1 resultado = crearPolF1("R");
    for (int i = 1; i < p1.vec[0] + 2; i++)
    {
        for (int j = 1; j < p2.vec[0] + 2; j++)
        {
            int nuevoCoef = p1.vec[i] * p2.vec[j];
            int nuevoExp = (p1.vec[0] + 1 - i) + (p2.vec[0] + 1 - j);
            insertarTermino(resultado, nuevoCoef, nuevoExp);
        }
    }
    return resultado;
}

float evaluarPolinomio(const PolF1 &p, float x)
{
    float resultado = 0;
    for (int i = 1; i < p.vec[0] + 2; i++)
        resultado = resultado + p.vec[i] * pow(x, p.vec[0] + 1 - i);
    return resultado;
}

PolF1 derivarPolinomio(const PolF1 &p)
{
    PolF1 resultado = crearPolF1("R");
    for (int i = 1; i < p.vec[0] + 2; i++)
    {
        int exp = p.vec[0] + 1 - i;
        if (exp != 0)
            insertarTermino(resultado, p.vec[i] * exp, exp - 1);
    }
    return resultado;
}

int contarTerminos(const PolF1 &p)
{
    int contador = 0;
    for (int i = 1; i < p.vec[0] + 2; i++)
    {
        if (p.vec[i] != 0)
            contador++;
    }
    return contador;
}

int gradoPolinomio(const PolF1 &p)
{
    return p.vec[0];
}

#include "PolF2.cpp"
#include "PolF3.cpp"

PolF2 dividir(const PolF1 &a, Termino *b)
{
    PolF2 cociente = crearPolF2("Q");

    PolF1 resto = crearPolF1("Resto");
    for (int i = 1; i < a.vec[0] + 2; i++)
        insertarTermino(resto, a.vec[i], a.vec[0] + 1 - i);

    while (b != nullptr && gradoPolinomio(resto) >= b->exponente)
    {
        int t = resto.vec[1] / b->coeficiente;
        if (t == 0)
            break;
        int expQ = resto.vec[0] - b->exponente;
        insertarTermino(cociente, t, expQ);

        for (Termino *actual = b; actual != nullptr; actual = actual->siguiente)
            insertarTermino(resto, -t * actual->coeficiente, expQ + actual->exponente);
    }

    destruirPolinomio(resto);
    return cociente;
}

#endif

/*Profe, si ve comandos que no nos enseñó fue que se los tuve que consultar a Claude porque
habían unos errores que no se me resolvían con nada, lo mismo con la pintada de esos polinomios :((*/