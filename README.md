# Lista zadań — Projekt Job-Shop Scheduling

## 1. Wczytywanie danych

- [x] Zaimplementować wczytywanie instancji orlib
- [x] Zaimplementować wczytywanie instancji Taillarda.
- [x] Odczytywać liczbę zadań i maszyn.
- [x] Zapisywać kolejność operacji w każdym zadaniu.
- [x] Zapisywać dla każdej operacji numer maszyny i czas wykonania.
- [x] Obsłużyć operacje o czasie wykonania równym `0`.
- [x] Obsłużyć przypadki, w których zadanie wraca na wcześniej odwiedzoną maszynę. 
- [x] Dodać możliwość przetwarzania tylko pierwszych `N` zadań.

## 2. Wspólna reprezentacja harmonogramu

- [x] Opracować strukturę przechowującą harmonogram.
- [x] Zapisywać czasy rozpoczęcia i zakończenia operacji.
- [x] Zaimplementować obliczanie długości harmonogramu (*makespan*).
- [x] Zaimplementować sprawdzanie poprawności harmonogramu:
  - [x] Operacje w każdym zadaniu zachowują kolejność technologiczną.
  - [x] Dwie operacje nie wykonują się jednocześnie na tej samej maszynie.
  - [x] Czasy rozpoczęcia operacji są nieujemne.
  - [x] Operacje o czasie wykonania `0` są uwzględnione w wyniku.
- [x] Przygotować wspólny format zapisu wyników dla obu algorytmów.

## 3. Algorytm zachłanny (Greedy) rozwiązanie 1

- [x] Określić, które operacje mogą zostać w danym momencie zaplanowane.
- [x] Wybrać regułę priorytetu operacji, np. najkrótszy czas wykonania.
- [x] Wyznaczać najwcześniejszy możliwy czas rozpoczęcia operacji.
- [x] Aktualizować dostępność maszyn i postęp realizacji zadań.
- [x] Powtarzać proces, aż wszystkie operacje zostaną zaplanowane.
- [x] Sprawdzić poprawność wygenerowanego harmonogramu.
- [x] Zmierzyć czas działania i długość harmonogramu.

## 4. Symulowane wyżarzanie (Simulated Annealing, SA, metaheurystyka) rozwiązanie 2

- [x] Wykorzystać algorytm zachłanny do wygenerowania rozwiązania początkowego.
- [x] Opracować reprezentację rozwiązania umożliwiającą jego modyfikowanie.
- [x] Zaimplementować operator sąsiedztwa, który zmienia kolejność operacji lub ich priorytety.
- [x] Zapewnić, że wygenerowane rozwiązania respektują ograniczenia problemu.
- [x] Obliczać długość harmonogramu dla nowych rozwiązań.
- [x] Akceptować rozwiązania poprawiające wynik.
- [x] Umożliwić probabilistyczną akceptację gorszych rozwiązań.
- [x] Ustalić temperaturę początkową.
- [x] Zaimplementować schemat obniżania temperatury.
- [x] Ustalić warunek zakończenia algorytmu.
- [x] Zapamiętywać najlepsze znalezione rozwiązanie.
- [ ] Przetestować różne parametry algorytmu.
- [x] Zmierzyć czas działania i długość najlepszego harmonogramu.

## 5. Uruchamianie programu i format wyników

- [ ] Umożliwić uruchamianie programu z poziomu terminala.
- [ ] Obsłużyć argumenty wiersza poleceń, np. nazwę pliku i liczbę zadań.
- [ ] Wypisywać długość harmonogramu (*makespan*) w pierwszej linii.
- [ ] Wypisywać po jednej linii na każde zadanie.
- [ ] W każdej linii wypisywać czasy rozpoczęcia operacji w kolejności technologicznej.
- [ ] Uwzględnić wszystkie operacje, również te o czasie wykonania `0`.
- [ ] Nie modyfikować plików wejściowych.
- [ ] Zapewnić kompilację za pomocą `g++` w systemie Linux lub Cygwin.

## 6. Testowanie i pomiary

- [ ] Przetestować wczytywanie danych dla obu formatów.
- [ ] Sprawdzić poprawność harmonogramów na instancjach `fs1`, `fs2` i `fs3`.
- [ ] Przetestować rozwiązanie dla instancji `Tai70`.
- [ ] Sprawdzić, czy dla `Tai70` długość harmonogramu spełnia wymaganie pierwszego kwartylu: **3387**.
- [ ] Zmierzyć czas działania i jakość rozwiązań dla instancji `ta20`–`ta25`.
- [ ] Zmierzyć czas działania dla kolejnych wartości `N = 1, 2, ..., 20` na instancji `ta25`.
- [ ] Porównać wyniki algorytmu zachłannego i symulowanego wyżarzania.
- [ ] Zebrać czasy wykonania i długości uzyskanych harmonogramów.
- [ ] Przygotować tabele z wynikami pomiarów.
- [ ] Opisać wykorzystane parametry i konfiguracje algorytmów.
- [ ] Sformułować wnioski dotyczące jakości rozwiązań i czasu działania.
