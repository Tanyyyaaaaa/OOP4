#include <iostream>
#include <memory>
#include "array.h"
#include "triangle.h"
#include "square.h"
#include "octagon.h"
#include "point.h"
#include "figure.h"

using namespace std;

void demonstrate_predefined_figures() {
    cout << "Predefined figures demo\n";
    
    Array<shared_ptr<Figure<double>>> figures;
    
    auto triangle = make_shared<Triangle<double>>(
        Point<double>(0.0, 0.0),
        Point<double>(1.0, 0.0),
        Point<double>(0.5, 0.866)
    );
    
    auto square = make_shared<Square<double>>(
        Point<double>(0.707, 0.707),
        Point<double>(-0.707, 0.707),
        Point<double>(-0.707, -0.707),
        Point<double>(0.707, -0.707)
    );
    
    auto octagon = make_shared<Octagon<double>>(
        Point<double>(1.0, 0.0),
        Point<double>(0.707, 0.707),
        Point<double>(0.0, 1.0),
        Point<double>(-0.707, 0.707),
        Point<double>(-1.0, 0.0),
        Point<double>(-0.707, -0.707),
        Point<double>(0.0, -1.0),
        Point<double>(0.707, -0.707)
    );

    figures.add(move(triangle));
    figures.add(move(square));
    figures.add(move(octagon));

    cout << "\nAll figures:\n";
    for (size_t i = 0; i < figures.size(); ++i) {
        cout << "Figure " << i << ": " << *figures[i] << endl;
    }
    
    cout << "\nTotal area: " << figures.total_area() << endl;
    
    figures.remove(1);
    cout << "\nAfter removing figure at index 1:\n";
    cout << "Total area: " << figures.total_area() << endl;
    
    cout << "\nRemaining figures:\n";
    for (size_t i = 0; i < figures.size(); ++i) {
        cout << "Figure " << i << ": " << *figures[i] << endl;
    }
}

void interactive_mode() {
    cout << "Enter figures:\n";
    cout << "1 - Triangle (3 points)\n";
    cout << "2 - Square (4 points)\n"; 
    cout << "3 - Octagon (8 points)\n";
    cout << "l - List all figures\n";
    cout << "r - Remove figure\n";
    cout << "t - Show total area\n";
    cout << "q - Quit\n\n";

    Array<shared_ptr<Figure<double>>> figures;
    char choice;
    
    while (cout << "Enter choice: " && cin >> choice) {
        if (choice == 'q') break;
        
        try {
            switch (choice) {
                case '1': {
                    auto triangle = make_shared<Triangle<double>>();
                    cout << "Enter 3 points for triangle:\n";
                    cin >> *triangle;
                    figures.add(move(triangle));
                    cout << "Triangle added. Total figures: " << figures.size() << "\n\n";
                    break;
                }
                case '2': {
                    auto square = make_shared<Square<double>>();
                    cout << "Enter 4 points for square:\n";
                    cin >> *square;
                    figures.add(move(square));
                    cout << "Square added. Total figures: " << figures.size() << "\n\n";
                    break;
                }
                case '3': {
                    auto octagon = make_shared<Octagon<double>>();
                    cout << "Enter 8 points for octagon:\n";
                    cin >> *octagon;
                    figures.add(move(octagon));
                    cout << "Octagon added. Total figures: " << figures.size() << "\n\n";
                    break;
                }
                case 'l': {
                    if (figures.size() == 0) {
                        cout << "No figures in array.\n";
                    } else {
                        cout << "\nAll figures:\n";
                        for (size_t i = 0; i < figures.size(); ++i) {
                            cout << "[" << i << "] " << *figures[i] << endl;
                        }
                    }
                    break;
                }
                case 'r': {
                    if (figures.size() == 0) {
                        cout << "No figures to remove.\n";
                    } else {
                        cout << "Enter index to remove (0-" << figures.size()-1 << "): ";
                        size_t index;
                        cin >> index;
                        figures.remove(index);
                        cout << "Figure removed. Total figures: " << figures.size() << "\n";
                    }
                    break;
                }
                case 't': {
                    cout << "Total area: " << figures.total_area() << endl;
                    break;
                }
                default:
                    cout << "Unknown command\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

void demonstrate_specific_types() {
    cout << "\nSpecific type demo\n";
    
    Array<shared_ptr<Triangle<double>>> triangle_array;
    auto triangle1 = make_shared<Triangle<double>>(
        Point<double>(0.0, 0.0),
        Point<double>(2.0, 0.0),
        Point<double>(1.0, 1.732)
    );
    
    triangle_array.add(move(triangle1));
    
    cout << "Triangle array size: " << triangle_array.size() << endl;
    cout << "Triangle array total area: " << triangle_array.total_area() << endl;
    
    Array<double> simple_array;
    simple_array.add(5.5);
    simple_array.add(3.2);
    simple_array.add(7.1);
    cout << "Simple array total: " << simple_array.total_area() << endl;
}

void test_comparison_and_clone() {
    cout << "Comparison and clone testn";
    
    Triangle<double> t1(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(0.5, 0.866)
    );
    
    Triangle<double> t2 = t1;
    
    if (t1 == t2) {
        cout << "Triangles are equal\n";
    }
    
    auto clone = t1.clone();
    if (t1 == *clone) {
        cout << "Clone works correctly\n";
    }
}

int main() {
    try {
        demonstrate_predefined_figures();
        interactive_mode();
        demonstrate_specific_types();
        test_comparison_and_clone();
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}