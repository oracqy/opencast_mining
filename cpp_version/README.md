# Optymalizacja Wydobycia Odkrywkowego (Opencast Mining) 

Niniejsze repozytorium zawiera sformułowanie matematyczne oraz rozwiązanie obliczeniowe klasycznego problemu **Opencast Mining** (Problem 12.14 z książki H. Paula Williamsa *"Model Building in Mathematical Programming"*).

Projekt demonstruje wykorzystanie technik Badań Operacyjnych (Operations Research) do maksymalizacji zysku z operacji wydobywczej przy jednoczesnym zachowaniu ścisłych ograniczeń geologicznych. Problem został rozwiązany przy użyciu dwóch różnych podejść:
1. **C++** z wykorzystaniem biblioteki IBM ILOG CPLEX Concert Technology.
2. **OPL (Optimization Programming Language)** w środowisku IBM ILOG CPLEX Optimization Studio.

---

## Opis Problemu
Planowana jest kopalnia odkrywkowa na siatce podzielonej na cztery poziomy (od powierzchni - Poziom 1, aż do najniższego - Poziom 4). Każdy blok rudy posiada określoną zawartość czystego surowca (wahającą się od 0.25% do 12.0%).
* Wydobycie każdego bloku wiąże się z konkretnym kosztem zależnym od głębokości.
* Sprzedaż wydobytej czystej rudy generuje przychód (£2,000 za każdy 1% czystej rudy).
* **Ograniczenie Geologiczne:** Aby wydobyć jakikolwiek blok na poziomie $L$, należy najpierw wydobyć cztery bloki znajdujące się bezpośrednio nad nim na poziomie $L-1$. Gwarantuje to zachowanie bezpiecznego kąta nachylenia zbocza wynoszącego 45 stopni.

Celem jest dokładne określenie, które bloki powinny zostać wydobyte, aby zmaksymalizować całkowity zysk netto.

---


### Funkcja Celu:
Maksymalizacja Zysku = Suma (Przychód - Koszt Wydobycia) dla wszystkich wydobytych bloków.

### Ograniczenia:
Dla bloku $k$ na poziomie $L$ i jego czterech bloków przykrywających $a, b, c, d$ na poziomie $L-1$:
$x_k - x_a \le 0$
$x_k - x_b \le 0$
$x_k - x_c \le 0$
$x_k - x_d \le 0$

---

## Kompilacja i uruchomienie (Wersja C++)

Aby poprawnie skompilować kod z wykorzystaniem bibliotek CPLEX na systemie Windows, upewnij się, że środowisko VS Code jest uruchomione przez terminal z narzędziami x64.

1. Otwórz swój plik z kodem C++ (np. `main.cpp`).
2. Skompiluj `main.cpp`.
3. Jeśli nie ma błędów, wygenerowany zostanie plik `main.exe`.
4. Następnie uruchom w terminalu .\main.exe, aby otrzymać wyniki.
   

## Wyniki i Analiza Ekonomiczna

Model został pomyślnie rozwiązany przy użyciu silnika CPLEX.

### 1. Optymalne Rozwiązanie
* **Maksymalny Zysk:** £17,500
* **Strategia:** Model ustalił, że najbardziej opłacalnym działaniem jest dokopanie się do bardzo bogatego bloku (12% rudy) zlokalizowanego na poziomie 3. Aby do niego dotrzeć, należy wydobyć 4 bloki na poziomie 2 oraz 9 bloków na poziomie 1. Poziom 4 uznano za nieopłacalny i pozostawiono nienaruszony. Co ciekawe, model świadomie zaakceptował straty finansowe na niektórych płytkich blokach powierzchniowych, wiedząc, że zyski z bogatego bloku na poziomie 3 z nawiązką zrekompensują te koszty.

### 2. Koszty Zredukowane (Reduced Costs)
Relaksacja do programowania liniowego (LP) pozwoliła nam na obliczenie Kosztów Zredukowanych dla niewydobytych bloków. Na przykład:
* **Blok 11 (Poziom 1)**: Ten blok nie został wydobyty. Jego koszt zredukowany wynosi £2,000. Oznacza to, że jego wewnętrzna wartość (np. cena rudy) musiałaby wzrosnąć o £2,000, aby osiągnął on próg rentowności, przy którym stałby się na tyle opłacalny, by zmienić nasz optymalny plan wydobycia.

### 3. Ceny Dualne (Shadow Prices)
Ceny dualne ujawniły ograniczenia będące tzw. wąskimi gardłami (Opportunity Costs).
* Cena dualna dla jednego z ograniczeń poziomu 3 wynosi **£14,000**.
* **Interpretacja:** Gdybyśmy dysponowali technologią, która pozwoliłaby nam zignorować zasadę nachylenia 45 stopni tylko dla tego jednego, konkretnego ograniczenia (np. kopiąc bezpośredni tunel do bogatego bloku bez usuwania jałowej skały nad nim), nasz całkowity zysk natychmiast wzrósłby o £14,000.

---

## Struktura Repozytorium
* `/cpp_version`: Zawiera plik `main.cpp` wykorzystujący API C++ CPLEX. Dołączono plik `tasks.json` do kompilacji za pomocą MSVC na systemie Windows.
* `/opl_version`: Zawiera pliki `.mod` i `.dat` gotowe do uruchomienia bezpośrednio w środowisku IBM ILOG CPLEX Optimization Studio.

## Użyte Technologie
* **C++17**
* **IBM ILOG CPLEX Optimization Studio** (Community Edition 22.1.2)
* **OPL** (Optimization Programming Language)
* **Visual Studio Code** (z kompilatorem MSVC)