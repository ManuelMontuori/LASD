
#include "zlasdtest/test.hpp"
#include "zmytest/test.hpp"


/* ************************************************************************** */

#include <iostream>
#include <limits>

/* ************************************************************************** */

int main() {
  int choice;
  do {
    std::cout << std::endl;
    std::cout << "*******************" << std::endl;
    std::cout << "Librerie LASD 2024 - Montuori Manuel N86//1690" << std::endl;
    std::cout << "*******************" << std::endl;
    std::cout << "Menu" << std::endl;
    std::cout << "*******************" << std::endl;
    std::cout << "1) Test personali" << std::endl;
    std::cout << "2) Test Docente" << std::endl;
    std::cout << "3) Esci" << std::endl;
    while(!(std::cin >> choice) || (choice != 1 && choice != 2 && choice != 3)) {
      std::cin.clear(); // resetta lo stato di errore
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // svuota il buffer di input
      std::cout << "Scelta non corretta, premere 1, 2 o 3 " << std::endl;
    }
    if(choice == 1)
      mytest();
    else if(choice == 2)
      lasdtest();
  }
  while (choice!=3);
  return 0;
}

