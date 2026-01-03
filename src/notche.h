#ifndef NOTCHE_H_INCLUDED
#define NOTCHE_H_INCLUDED

/**
 * \mainpage Tetris 
 * \section intro Opis rozgrywki
 * Gra rozpoczyna się na prostokątnej planszy (początkowo pustej) zwanej tetrionem lub    matriksem, ułożonej krótszym bokiem w poziomie. Tetrion ma wymiary 20 wierszy na 10 kolumn. W trakcie gry, pośrodku górnej krawędzi planszy, pojawiają się pojedynczo klocki złożone z czterech małych kwadratów nazywanych też blokami. Klocki te przemieszczają się w kierunku dolnej krawędzi w miarę możliwości. Kiedy jeden klocek opadnie na samo dno, zostaje unieruchomiony, a następny ukazuje się u góry planszy. Gra trwa aż do momentu, w którym klocek nie będzie mógł pojawić się na planszy. Zadaniem gracza jest układanie ich na planszy (poprzez wykorzystanie rotacji i przesuwanie klocków w poziomie) w taki sposób, aby kwadraty składające się na nie utworzyły wiersz na całej szerokości prostokąta. W takiej sytuacji wiersz ten zostaje usunięty, a pozostałe klocki opadają w kierunku dna, tworząc więcej przestrzeni dla następnych elementów. Po usunięciu określonej liczby wierszy prędkość gry wzrasta o pół sekundy, co utrudnia tym samym precyzyjne sterowanie kolejnymi blokami. Możliwe jest jednoczesne usunięcie maksymalnie 4 wierszy – umożliwia to klocek „I”. Sytuacja taka nosi nazwę identyczną jak gra, czyli „tetris”.
 * \section next Techniczny opis
 * Aplikacja Tetris stworzona przy pomocy biblioteki GTK. Program składa się z okna, w którym będzie tetrion, panel z wynikiem i podglądem następnej generowanej kostki oraz przyciski: nowa gra, zapis, wczytywanie, pauza, tabela wyników oraz wyjście. Plik binarny zapisu gry będzie zawierał datę zapisania, ilość punktów oraz stan gry w danym momencie. Zapis gry odbywał się będzie przy użyciu małej biblioteki własnego autorstwa(Serializer) napisanej w języku C(kod zostanie dołączony do projektu, ponieważ jest to samodzielna jego część). Sterowanie odbywać się będzie za pomocą klawiszy strzałek: lewo(przesunięcie w lewo klocka), prawo(przesunięcie w prawo klocka), dół(przyspieszenie opadania klocka) oraz góra, dzięki której będziemy mogli obracać klocek. Kod zostanie podzielony na trzy główne moduły: Serializer, model gry oraz graficzny interfejs użytkownika. 
 * 1. Serializer - posiada funkcjonalność zapisu typów: bajt, char, short, int, long, String(łańcuch/tablica znaków),float, double oraz struktury data(short, bajt, short), struktury godzina(bajt, bajt, bajt). Biblioteka jest podzielona na moduły: Writer(odpowiada za zapis odpowiednich danych do bufora typu byte), Reader(odpowiada za odczyt danych z bufora i ich konwersję do odpowiedniego typu), FileReader (odpowiada za obsługę plików binarnych) oraz plik Type, gdzie zdefiniowane są wszystkie dostępne typy danych(dlatego, że korzystam z stałych rozmiarowo typów z inttypes.h), 
 * 2. GUI – zawiera kod dotyczący interfejsu graficznego, 
 * 3. Model gry - zawiera kod modelujący warstwę logiczną gry.
 */
#define SAVEGAME_SIZE 326 // size of savegame in bytes - it's here because it's usable in more than 1 place

#include "file/filereader.h"
#include "serializer/serializer.h"
#include "type/types.h"
#include "gui/gui.h"

#endif
