
#include "zlasdtest/test.hpp"

#include "zmytest/test.hpp"

/* ************************************************************************** */

#include <iostream>

/* ************************************************************************** */

int main() {
  std::cout << "LASD Libraries 2025" << std::endl;
  while(true) {

  
  std::cout << "Scegli tipo di test (1 LASDTEST/2 MYTEST/0 USCITA):" << std::endl;
  int risposta;
  std::cin >> risposta;

 
  switch(risposta){
    case 1:
      std::cout << "Test LasdTest" << std::endl;
      lasdtest();
      break;


  
      case 2:
      std::cout << "Test MyTest" << std::endl;
      mytest();
      break;

      case 0:
      std::cout << "Uscita." << std::endl;
      return 0;



      default:
      std::cout << "Scelta non valida. Uscita dal programma." << std::endl;
      break;

  }
   

 

}

  std::cout << "End of tests" << std::endl;
  return 0;
}
