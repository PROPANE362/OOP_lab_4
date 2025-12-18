#include <iostream>
#include <memory>
#include <string>
#include "Point.hpp"
#include "Figure.hpp"
#include "Triangle.hpp"
#include "Square.hpp"
#include "Rectangle.hpp"
#include "Array.hpp"
using namespace std;

template<Scalar T>
double totalArea(const Array<shared_ptr<Figure<T>>>& arr) {
    double sum = 0;
    for (size_t i = 0; i < arr.size(); ++i)
        sum += arr[i]->area();
    return sum;
}

template<Scalar T>
void showAll(const Array<shared_ptr<Figure<T>>>& arr) {
    cout << "\n=== Figuri ===\n";
    for (size_t i = 0; i < arr.size(); ++i) {
        cout << "\n[" << i << "]:\n";
        cout << *arr[i];
    }
    cout << "\nUsego: " << totalArea(arr) << "\n";
}

void menu() {
    cout << "\nChe hosh?\n";
    cout << "1. +Triugoli\n";
    cout << "2. +Kvadrati\n";
    cout << "3. +pryamougoli\n";
    cout << "4. Pokaji\n";
    cout << "5. udilitb roblox\n";
    cout << "6. obshaya ploshyad\n";
    cout << "7. demonstraciya piskbi\n";
    cout << "0. Domoy volter\n";
    cout << "> ";
}

void demo() {
    cout << "\n=== Demonstraciya Array<Figure<int>*> ===\n";
    Array<shared_ptr<Figure<int>>> figs;
    figs.add(make_shared<Triangle<int>>(0, 0, 10));
    figs.add(make_shared<Square<int>>(5, 5, 8));
    figs.add(make_shared<Rectangle<int>>(10, 10, 12, 1.5));
    showAll(figs);

    cout << "\n=== Demonstraciya Array<Square<int>> ===\n";
    Array<Square<int>> squares;
    squares.add(Square<int>(0, 0, 5));
    squares.add(Square<int>(10, 10, 7));
    squares.add(Square<int>(20, 20, 3));

    double sqSum = 0;
    for (size_t i = 0; i < squares.size(); ++i) {
        cout << "\n[" << i << "]:\n" << squares[i];
        sqSum += static_cast<double>(squares[i]);
    }
    cout << "\nVsego kvadratov: " << sqSum << "\n";

    cout << "\n=== shema hotbi ===\n";
    Array<Triangle<double>> t1;
    t1.add(Triangle<double>(0, 0, 10));
    t1.add(Triangle<double>(5, 5, 15));
    cout << "Do: t1.size=" << t1.size() << "\n";
    Array<Triangle<double>> t2 = move(t1);
    cout << "Posle: t1.size=" << t1.size() << ", t2.size=" << t2.size() << "\n";

    cout << "\n=== copiri i sravni ===\n";
    Square<double> s1(0, 0, 10);
    Square<double> s2(5, 5, 10);
    Square<double> s3(s1);
    cout << "s1 plosha: " << static_cast<double>(s1) << "\n";
    cout << "s2 plosha: " << static_cast<double>(s2) << "\n";
    cout << "s3 plosha: " << static_cast<double>(s3) << "\n";
    cout << "s1==s2: " << (s1 == s2 ? "yes" : "no") << "\n";
    cout << "s1==s3: " << (s1 == s3 ? "yes" : "no") << "\n";
}

int main() {
    cout << "=== figurki ===\n";

    Array<shared_ptr<Figure<double>>> figs;
    int ch;

    do {
        menu();
        cin >> ch;

        switch (ch) {
            case 1: {
                cout << "center X center Y radius: ";
                double cx, cy, r;
                cin >> cx >> cy >> r;
                figs.add(make_shared<Triangle<double>>(cx, cy, r));
                cout << "Imeeca.\n";
                break;
            }
            case 2: {
                cout << "center X center Y radius: ";
                double cx, cy, r;
                cin >> cx >> cy >> r;
                figs.add(make_shared<Square<double>>(cx, cy, r));
                cout << "Imeeca.\n";
                break;
            }
            case 3: {
                cout << "center X center Y radius ratio: ";
                double cx, cy, r, ratio;
                cin >> cx >> cy >> r >> ratio;
                figs.add(make_shared<Rectangle<double>>(cx, cy, r, ratio));
                cout << "Imeeca.\n";
                break;
            }
            case 4:
                if (figs.empty()) cout << "Nema(.\n";
                else showAll(figs);
                break;
            case 5: {
                if (figs.empty()) {
                    cout << "Nema(.\n";
                } else {
                    cout << "Index (0-" << figs.size() - 1 << "): ";
                    size_t idx;
                    cin >> idx;
                    try {
                        figs.del(idx);
                        cout << "explode.png.\n";
                    } catch (const out_of_range& e) {
                        cout << "Oshibke: " << e.what() << "\n";
                    }
                }
                break;
            }
            case 6:
                cout << "Vsego: " << totalArea(figs) << "\n";
                break;
            case 7:
                demo();
                break;
            case 0:
                cout << "BB!\n";
                break;
            default:
                cout << "hernya.\n";
        }
    } while (ch != 0);

    return 0;
}
