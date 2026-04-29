/*********************************************
 * OPL 22.1.2.0 Model
 * Author: Maciek
 * Creation Date: 29 kwi 2026 at 17:18:29
 *********************************************/

 // 1. Definicja rozmiarów siatek (od 1 do N)
range L1 = 1..4;
range L2 = 1..3;
range L3 = 1..2;

// 2. Połączenie z plikiem danych (.dat)
float Val1[L1][L1] = ...;
float Val2[L2][L2] = ...;
float Val3[L3][L3] = ...;
float Val4 = ...;

// 3. Parametry ekonomiczne
float Cost1 = 3000;
float Cost2 = 6000;
float Cost3 = 8000;
float Cost4 = 10000;
float Rev = 2000; // Zysk z 1% rudy

// 4. Przeliczenie zysku na czysto dla każdego bloku
float Profit1[i in L1][j in L1] = Val1[i][j] * Rev - Cost1;
float Profit2[i in L2][j in L2] = Val2[i][j] * Rev - Cost2;
float Profit3[i in L3][j in L3] = Val3[i][j] * Rev - Cost3;
float Profit4 = Val4 * Rev - Cost4;

// 5. Zmienne decyzyjne (ciągłe od 0.0 do 1.0 dla analizy wrażliwości)
dvar float+ x1[L1][L1] in 0..1;
dvar float+ x2[L2][L2] in 0..1;
dvar float+ x3[L3][L3] in 0..1;
dvar float+ x4 in 0..1;

// 6. Funkcja celu: Maksymalizacja zysku
maximize
  sum(i in L1, j in L1) Profit1[i][j] * x1[i][j] +
  sum(i in L2, j in L2) Profit2[i][j] * x2[i][j] +
  sum(i in L3, j in L3) Profit3[i][j] * x3[i][j] +
  Profit4 * x4;

// 7. Ograniczenia geologiczne (kąt nachylenia)
subject to {
  // Blok na poziomie 2 wymaga wykopania 4 bloków nad nim (poziom 1)
  forall(i in L2, j in L2) {
    ctL2_a: x2[i][j] <= x1[i][j];
    ctL2_b: x2[i][j] <= x1[i+1][j];
    ctL2_c: x2[i][j] <= x1[i][j+1];
    ctL2_d: x2[i][j] <= x1[i+1][j+1];
  }
  
  // Blok na poziomie 3 wymaga wykopania 4 bloków nad nim (poziom 2)
  forall(i in L3, j in L3) {
    ctL3_a: x3[i][j] <= x2[i][j];
    ctL3_b: x3[i][j] <= x2[i+1][j];
    ctL3_c: x3[i][j] <= x2[i][j+1];
    ctL3_d: x3[i][j] <= x2[i+1][j+1];
  }
  
  // Blok na poziomie 4 wymaga wykopania 4 bloków nad nim (poziom 3)
  ctL4_a: x4 <= x3[1][1];
  ctL4_b: x4 <= x3[2][1];
  ctL4_c: x4 <= x3[1][2];
  ctL4_d: x4 <= x3[2][2];
}