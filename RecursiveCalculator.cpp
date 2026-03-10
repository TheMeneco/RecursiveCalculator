#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <functional>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <limits>
#include <algorithm>
#include <clocale>

using namespace std;

const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string CYAN = "\033[36m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string RED = "\033[31m";
const string MAGENTA = "\033[35m";
const string WHITE = "\033[97m";
const string DIM = "\033[2m";

void setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
    setlocale(LC_ALL, "");
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausar() {
    cout << DIM << "\n  Presiona Enter para continuar..." << RESET;
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    cin.get();
}

void printHeader() {
    cout << CYAN << BOLD;
    cout << "\n  +==================================================+\n";
    cout << "  |   SOLUCIONADOR DE RELACIONES DE RECURRENCIA   | By: Johan Danilo\n";
    cout << "  +==================================================+\n";
    cout << RESET;
}

void printSep(char c = '-', int w = 56) {
    cout << DIM << "  " << string(w, c) << "\n" << RESET;
}

double inputDouble(const string& prompt) {
    double val;
    while (true) {
        cout << YELLOW << "  " << prompt << RESET;
        if (cin >> val) break;
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
        cout << RED << "  Valor invalido. Intenta de nuevo.\n" << RESET;
    }
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    return val;
}

int inputInt(const string& prompt, int minVal = 0, int maxVal = 10000) {
    int val;
    while (true) {
        cout << YELLOW << "  " << prompt << RESET;
        if (cin >> val && val >= minVal && val <= maxVal) break;
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
        cout << RED << "  Valor invalido (rango: " << minVal << " - " << maxVal << ").\n" << RESET;
    }
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    return val;
}

// =============================================
//  MODULO 1: Recurrencia Lineal Personalizada
// =============================================
void moduloLineal() {
    clearScreen(); printHeader();
    cout << MAGENTA << BOLD << "\n  [ RECURRENCIA LINEAL PERSONALIZADA ]\n" << RESET;
    cout << DIM << "  T(n) = c1*T(n-1) + c2*T(n-2) + ... + d\n\n" << RESET;

    int orden = inputInt("Orden de la recurrencia (1-10): ", 1, 10);
    vector<double> coefs(orden);
    cout << "\n  " << CYAN << "Ingresa los coeficientes:\n" << RESET;
    for (int i = 0; i < orden; i++) {
        ostringstream oss;
        oss << "c" << (i + 1) << " (coeficiente de T(n-" << (i + 1) << ")): ";
        coefs[i] = inputDouble(oss.str());
    }
    double termIndep = inputDouble("Termino independiente (0 si no hay): ");

    cout << "\n  " << CYAN << "Condiciones iniciales:\n" << RESET;
    vector<double> iniciales(orden);
    for (int i = 0; i < orden; i++) {
        ostringstream oss; oss << "T(" << i << ") = ";
        iniciales[i] = inputDouble(oss.str());
    }
    int n = inputInt("\n  Calcular hasta T(n), n = ", orden, 200);

    vector<double> T(n + 1);
    for (int i = 0; i < orden; i++) T[i] = iniciales[i];
    for (int i = orden; i <= n; i++) {
        T[i] = termIndep;
        for (int j = 0; j < orden; j++) T[i] += coefs[j] * T[i - j - 1];
    }

    cout << "\n"; printSep('=');
    cout << GREEN << BOLD << "  " << setw(8) << "n" << setw(20) << "T(n)" << "\n" << RESET;
    printSep();
    for (int i = 0; i <= n; i++) {
        cout << (i % 2 == 0 ? WHITE : DIM);
        cout << "  " << setw(8) << i << setw(20) << fixed << setprecision(4) << T[i] << "\n" << RESET;
    }
    printSep('=');
    cout << GREEN << "\n  T(" << n << ") = " << BOLD << fixed << setprecision(4) << T[n] << RESET << "\n";

    cout << "\n" << YELLOW << "  Exportar a archivo? (s/n): " << RESET;
    string resp; getline(cin, resp);
    if (resp == "s" || resp == "S") {
        ofstream f("resultado_lineal.txt");
        f << "RELACION DE RECURRENCIA LINEAL\n" << "Orden: " << orden << "\n\n";
        f << setw(8) << "n" << setw(20) << "T(n)" << "\n" << string(28, '-') << "\n";
        for (int i = 0; i <= n; i++)
            f << setw(8) << i << setw(20) << fixed << setprecision(6) << T[i] << "\n";
        f.close();
        cout << GREEN << "  [OK] Guardado en 'resultado_lineal.txt'\n" << RESET;
    }
    pausar();
}

// =============================================
//  MODULO 2: Recurrencias Clasicas
// =============================================
void moduloClasicas() {
    clearScreen(); printHeader();
    cout << MAGENTA << BOLD << "\n  [ RECURRENCIAS CLASICAS ]\n\n" << RESET;
    cout << CYAN << "  [1] " << WHITE << "Fibonacci         " << DIM << "F(n) = F(n-1) + F(n-2)\n" << RESET;
    cout << CYAN << "  [2] " << WHITE << "Factorial         " << DIM << "n! = n*(n-1)!\n" << RESET;
    cout << CYAN << "  [3] " << WHITE << "Torres de Hanoi   " << DIM << "T(n) = 2T(n-1) + 1\n" << RESET;
    cout << CYAN << "  [4] " << WHITE << "Numeros de Catalan" << DIM << "  C(n) = sum C(i)*C(n-1-i)\n" << RESET;
    cout << CYAN << "  [5] " << WHITE << "Potencia de 2     " << DIM << "P(n) = 2*P(n-1)\n" << RESET;
    cout << CYAN << "  [6] " << WHITE << "Lucas             " << DIM << "L(n) = L(n-1) + L(n-2)\n" << RESET;
    cout << RED << "  [0] " << WHITE << "Volver\n\n" << RESET;

    int op = inputInt("  Selecciona: ", 0, 6);
    if (op == 0) return;
    int n = inputInt("  Calcular hasta n = ", 1, 100);
    vector<double> T(n + 1, 0);
    string nombre, formula;

    switch (op) {
    case 1: nombre = "Fibonacci";  formula = "F(n)=F(n-1)+F(n-2), F(0)=0,F(1)=1";
        T[0] = 0; if (n >= 1) T[1] = 1;
        for (int i = 2; i <= n; i++) T[i] = T[i - 1] + T[i - 2]; break;
    case 2: nombre = "Factorial";  formula = "n!=n*(n-1)!, 0!=1";
        T[0] = 1; for (int i = 1; i <= n; i++) T[i] = i * T[i - 1]; break;
    case 3: nombre = "Hanoi";      formula = "T(n)=2T(n-1)+1, T(1)=1";
        if (n >= 1) T[1] = 1; for (int i = 2; i <= n; i++) T[i] = 2 * T[i - 1] + 1; break;
    case 4: nombre = "Catalan";    formula = "C(0)=1, C(n)=sum C(i)*C(n-1-i)";
        T[0] = 1; for (int i = 1; i <= n; i++) { T[i] = 0; for (int j = 0; j < i; j++) T[i] += T[j] * T[i - 1 - j]; } break;
    case 5: nombre = "Potencia2";  formula = "P(n)=2*P(n-1), P(0)=1";
        T[0] = 1; for (int i = 1; i <= n; i++) T[i] = 2 * T[i - 1]; break;
    case 6: nombre = "Lucas";      formula = "L(n)=L(n-1)+L(n-2), L(0)=2,L(1)=1";
        T[0] = 2; if (n >= 1) T[1] = 1; for (int i = 2; i <= n; i++) T[i] = T[i - 1] + T[i - 2]; break;
    }

    cout << "\n"; printSep('=');
    cout << MAGENTA << BOLD << "  " << nombre << RESET << DIM << "  --  " << formula << "\n" << RESET;
    printSep('=');
    cout << GREEN << BOLD << "  " << setw(8) << "n" << setw(24) << "T(n)" << "\n" << RESET;
    printSep();
    int start = (op == 3) ? 1 : 0;
    for (int i = start; i <= n; i++) {
        cout << (i % 2 == 0 ? WHITE : DIM);
        cout << "  " << setw(8) << i << setw(24) << fixed << setprecision(0) << T[i] << "\n" << RESET;
    }
    printSep('=');
    cout << GREEN << "\n  T(" << n << ") = " << BOLD << fixed << setprecision(0) << T[n] << RESET << "\n";
    pausar();
}

// =============================================
//  MODULO 3: Teorema Maestro
// =============================================
void moduloMaestro() {
    clearScreen(); printHeader();
    cout << MAGENTA << BOLD << "\n  [ TEOREMA MAESTRO ]\n" << RESET;
    cout << DIM << "  T(n) = a*T(n/b) + n^c\n\n" << RESET;

    double a = inputDouble("a (subproblemas, a >= 1): ");
    double b = inputDouble("b (factor division, b > 1): ");
    double c = inputDouble("c (exponente de f(n)=n^c, ej: 1 para n, 0 para constante): ");

    if (a < 1 || b <= 1) {
        cout << RED << "\n  Error: a >= 1 y b > 1.\n" << RESET;
        pausar(); return;
    }

    double log_b_a = log(a) / log(b);
    cout << "\n"; printSep('=');
    cout << CYAN << BOLD << "  ANALISIS DEL TEOREMA MAESTRO\n" << RESET; printSep();
    cout << WHITE
        << "  T(n) = " << a << " * T(n/" << b << ") + n^" << c << "\n"
        << "  log_" << b << "(" << a << ") = " << fixed << setprecision(4) << log_b_a << "\n"
        << "  f(n) = n^" << c << "  -->  comparar con n^" << fixed << setprecision(4) << log_b_a << "\n\n";

    if (abs(c - log_b_a) < 0.001) {
        cout << GREEN << BOLD << "  CASO 2: c == log_b(a)\n" << RESET;
        cout << WHITE << "  T(n) = Theta( n^" << fixed << setprecision(4) << log_b_a << " * log(n) )\n";
    }
    else if (c < log_b_a - 1e-9) {
        cout << GREEN << BOLD << "  CASO 1: c < log_b(a)  -->  f(n) dominada\n" << RESET;
        cout << WHITE << "  T(n) = Theta( n^" << fixed << setprecision(4) << log_b_a << " )\n";
    }
    else {
        double ratio = a / pow(b, c);
        if (ratio < 1.0) {
            cout << GREEN << BOLD << "  CASO 3: c > log_b(a)  -->  f(n) domina\n" << RESET;
            cout << WHITE << "  Reg. a/b^c = " << fixed << setprecision(4) << ratio << " < 1  [OK]\n";
            cout << "  T(n) = Theta( n^" << c << " )\n";
        }
        else {
            cout << YELLOW << "  CASO 3: condicion de regularidad NO satisfecha.\n" << RESET;
            cout << "  Usa sustitucion o arbol de recursion.\n";
        }
    }
    printSep();

    int n = inputInt("\n  Simular hasta n = ", 1, 10000);
    cout << "\n  " << GREEN << BOLD << setw(10) << "n" << setw(18) << "T(n) aprox." << "\n" << RESET;
    printSep();
    map<int, double> memo;
    function<double(int)> calc = [&](int x) -> double {
        if (x <= 1) return 1;
        if (memo.count(x)) return memo[x];
        return memo[x] = a * calc(x / (int)b) + pow(x, c);
        };
    int paso = (std::max)(1, n / 15);
    for (int i = 1; i <= n; i += paso)
        cout << "  " << setw(10) << i << setw(18) << fixed << setprecision(2) << calc(i) << "\n";
    if (n % paso != 0)
        cout << "  " << setw(10) << n << setw(18) << fixed << setprecision(2) << calc(n) << "\n";
    printSep('=');
    pausar();
}

// =============================================
//  MODULO 4: Sistema de 2 recurrencias
// =============================================
void moduloSistema() {
    clearScreen(); printHeader();
    cout << MAGENTA << BOLD << "\n  [ SISTEMA DE 2 RECURRENCIAS ]\n" << RESET;
    cout << DIM << "  A(n) = a1*A(n-1) + a2*B(n-1)\n  B(n) = b1*A(n-1) + b2*B(n-1)\n\n" << RESET;

    cout << CYAN << "  Coeficientes de A(n):\n" << RESET;
    double a1 = inputDouble("  a1: "), a2 = inputDouble("  a2: ");
    cout << CYAN << "\n  Coeficientes de B(n):\n" << RESET;
    double b1 = inputDouble("  b1: "), b2 = inputDouble("  b2: ");
    cout << CYAN << "\n  Condiciones iniciales:\n" << RESET;
    double A0 = inputDouble("  A(0) = "), B0 = inputDouble("  B(0) = ");
    int n = inputInt("\n  Calcular hasta n = ", 1, 200);

    vector<double> A(n + 1), B(n + 1);
    A[0] = A0; B[0] = B0;
    for (int i = 1; i <= n; i++) {
        A[i] = a1 * A[i - 1] + a2 * B[i - 1];
        B[i] = b1 * A[i - 1] + b2 * B[i - 1];
    }

    cout << "\n"; printSep('=');
    cout << GREEN << BOLD << "  " << setw(8) << "n" << setw(18) << "A(n)" << setw(18) << "B(n)" << "\n" << RESET;
    printSep();
    for (int i = 0; i <= n; i++) {
        cout << (i % 2 == 0 ? WHITE : DIM);
        cout << "  " << setw(8) << i << setw(18) << fixed << setprecision(4) << A[i] << setw(18) << B[i] << "\n" << RESET;
    }
    printSep('=');
    cout << GREEN << "\n  A(" << n << ") = " << BOLD << A[n] << RESET
        << GREEN << "\n  B(" << n << ") = " << BOLD << B[n] << RESET << "\n";
    pausar();
}

// =============================================
//  MODULO 5: Analisis de crecimiento
// =============================================
void moduloAnalisis() {
    clearScreen(); printHeader();
    cout << MAGENTA << BOLD << "\n  [ ANALISIS DE CRECIMIENTO ]\n" << RESET;
    cout << DIM << "  Detecta O(1), O(log n), O(n), O(n^2), O(r^n)...\n\n" << RESET;

    double c1 = inputDouble("c1 (coef. de T(n-1)): ");
    double c2 = inputDouble("c2 (coef. de T(n-2)): ");
    double d = inputDouble("d  (termino independiente): ");
    double t0 = inputDouble("T(0) = "), t1 = inputDouble("T(1) = ");

    int n = 64;
    vector<double> T(n + 1);
    T[0] = t0; T[1] = t1;
    for (int i = 2; i <= n; i++) T[i] = c1 * T[i - 1] + c2 * T[i - 2] + d;

    cout << "\n"; printSep('=');
    cout << CYAN << BOLD << "  COCIENTE  T(n) / T(n-1)\n" << RESET; printSep();
    cout << GREEN << BOLD << "  " << setw(8) << "n" << setw(16) << "T(n)" << setw(16) << "ratio" << "\n" << RESET;
    printSep();
    for (int i = 2; i <= 20; i++) {
        double ratio = (T[i - 1] != 0) ? T[i] / T[i - 1] : 0;
        cout << (i % 2 == 0 ? WHITE : DIM);
        cout << "  " << setw(8) << i << setw(16) << fixed << setprecision(4) << T[i] << setw(16) << ratio << "\n" << RESET;
    }

    double r = (T[19] != 0 && T[20] != 0) ? T[20] / T[19] : 0;
    printSep();
    cout << YELLOW << BOLD << "\n  Ratio convergente ~ " << fixed << setprecision(4) << r << "\n\n" << RESET;

    if (abs(r - 1.0) < 0.01)  cout << GREEN << "  -> O(1) o constante\n" << RESET;
    else if (r > 1.0 && r < 1.01)      cout << GREEN << "  -> Muy lento (logaritmico posible)\n" << RESET;
    else if (abs(r - 1.618) < 0.05)  cout << GREEN << "  -> Tipo Fibonacci  O(phi^n) phi~1.618\n" << RESET;
    else if (abs(r - 2.0) < 0.05)  cout << GREEN << "  -> Exponencial O(2^n)\n" << RESET;
    else if (r > 1.0)             cout << GREEN << "  -> Exponencial O(" << fixed << setprecision(3) << r << "^n)\n" << RESET;
    else if (r < 1.0 && r>0)       cout << GREEN << "  -> Convergente a 0\n" << RESET;
    else                          cout << YELLOW << "  -> Patron no determinado\n" << RESET;

    printSep('=');
    pausar();
}

// =============================================
//  MENU PRINCIPAL
// =============================================
int main() {
    setupConsole();
    while (true) {
        clearScreen(); printHeader();
        cout << "\n";
        cout << CYAN << "  [1] " << WHITE << "Recurrencia Lineal Personalizada\n" << RESET;
        cout << DIM << "      T(n) = c1*T(n-1) + c2*T(n-2) + ... + d\n\n" << RESET;
        cout << CYAN << "  [2] " << WHITE << "Recurrencias Clasicas\n" << RESET;
        cout << DIM << "      Fibonacci, Factorial, Hanoi, Catalan...\n\n" << RESET;
        cout << CYAN << "  [3] " << WHITE << "Teorema Maestro\n" << RESET;
        cout << DIM << "      T(n) = a*T(n/b) + n^c\n\n" << RESET;
        cout << CYAN << "  [4] " << WHITE << "Sistema de 2 Recurrencias\n" << RESET;
        cout << DIM << "      A(n) = a1*A(n-1) + a2*B(n-1), B(n) = ...\n\n" << RESET;
        cout << CYAN << "  [5] " << WHITE << "Analisis de Crecimiento\n" << RESET;
        cout << DIM << "      Detecta O(1), O(n^s), O(r^n), etc.\n\n" << RESET;
        cout << RED << "  [0] " << WHITE << "Salir\n\n" << RESET;
        printSep();

        int op = inputInt("  Elige una opcion: ", 0, 5);
        switch (op) {
        case 1: moduloLineal();   break;
        case 2: moduloClasicas(); break;
        case 3: moduloMaestro();  break;
        case 4: moduloSistema();  break;
        case 5: moduloAnalisis(); break;
        case 0: cout << GREEN << "\n  Hasta luego!\n\n" << RESET; return 0;
        }
    }
}