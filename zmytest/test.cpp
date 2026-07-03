
#include <iostream>
#include <string>
#include <vector>
#include "../heap/vec/heapvec.hpp"
#include "../vector/vector.hpp"
#include "../vector/vector.hpp"
#include "../list/list.hpp"
#include "../set/vec/setvec.hpp"
#include "../set/lst/setlst.hpp"
#include "../set/set.hpp"
#include "../container/container.hpp"
#include "../container/dictionary.hpp"
#include "../container/linear.hpp"
#include "../container/mappable.hpp"
#include "../container/traversable.hpp"
#include "../container/testable.hpp"
#include "../heap/heap.hpp"
#include "../pq/pq.hpp"
#include "../pq/heap/pqheap.hpp"

using namespace std;
using namespace lasd;

void TestVectorInt() {
    cout << "\n=== TEST VECTOR<INT> ===" << endl;
    
    // Test costruttore
    Vector<int> vec1(5);
    cout << "1) Test size costruttore: " << (vec1.Size() == 5 ? "Corretto!" : "Errore!") << endl;
    
    // Test inserimento elementi
    for(unsigned long i = 0; i < vec1.Size(); i++) {
        vec1[i] = i + 1;
    }


    cout << "2) Elementi inseriti: ";
    vec1.Map([](const int& x) { cout << x << " "; });
    cout << endl;

    // Test operatore di copia
    Vector<int> vec2 = vec1;
    cout << "3) Test operatore copia (==): " << (vec1 == vec2 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore move
    Vector<int> vec3(move(vec2));
    cout << "4) Test operatore move: " << (vec2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "5) Test uguaglianza dopo move (vec1 == vec3): " << (vec1 == vec3 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore disuguaglianza
    vec3[0] = 100;
    cout << "6) Test disuguaglianza (!=): " << (vec1 != vec3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    vec1.Clear();
    cout << "7) Test Clear - Size: " << (vec1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "8) Test Clear - Empty: " << (vec1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Test Resize
    vec1.Resize(3);
    cout << "9) Test Resize - Nuova size: " << (vec1.Size() == 3 ? "Corretto!" : "Errore!") << endl;

    // Test Front/Back dopo resize e inserimento
    vec1[0] = 10;
    vec1[1] = 20;
    vec1[2] = 30;
    cout << "10) Test Front: " << (vec1.Front() == 10 ? "Corretto!" : "Errore!") << endl;
    cout << "11) Test Back: " << (vec1.Back() == 30 ? "Corretto!" : "Errore!") << endl;

    // Test Map e Fold
    vec1.Map([](int& x) { x *= 2; });

    int somma = 0;
    somma = vec1.Fold<int>([](const int& x, const int& acc) { return acc + x; }, 0);
    cout << "12) Test Map/Fold - somma dopo Map: " << (somma == 120 ? "Corretto!" : "Errore!") << endl;

    // Test Traverse 
    cout << "13) Test metodi Traverse:" << endl;

    cout << "PreOrder: ";
    vec1.PreOrderTraverse([](const int& x) { cout << x << " "; });
    cout << endl;

    cout << "PostOrder: ";
    vec1.PostOrderTraverse([](const int& x) { cout << x << " "; });
    cout << endl;

    cout << "Traverse: ";
    vec1.Traverse([](const int& x) { cout << x << " "; });
    cout << endl;

    try {
        vec1[5]; 
        cout << "14) Test accesso invalido: Errore!" << endl;
    } catch(out_of_range&) {
        cout << "14) Test accesso invalido: Corretto!" << endl;
    }
}



void TestVectorDouble() {
    cout << "\n=== TEST VECTOR<DOUBLE> ===" << endl;
    
    // Test costruttore
    Vector<double> vec1(5);
    cout << "1) Test size costruttore: " << (vec1.Size() == 5 ? "Corretto!" : "Errore!") << endl;
    
    // Test inserimento elementi
    for(unsigned long i = 0; i < vec1.Size(); i++) {
        vec1[i] = i + 1.5;
    }
    cout << "2) Elementi inseriti: ";
    vec1.Map([](const double& x) { cout << x << " "; });
    cout << endl;

    // Test operatore di copia
    Vector<double> vec2 = vec1;
    cout << "3) Test operatore copia (==): " << (vec1 == vec2 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore move
    Vector<double> vec3(move(vec2));
    cout << "4) Test operatore move: " << (vec2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "5) Test uguaglianza dopo move (vec1 == vec3): " << (vec1 == vec3 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore disuguaglianza
    vec3[0] = 100.5;
    cout << "6) Test disuguaglianza (!=): " << (vec1 != vec3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    vec1.Clear();
    cout << "7) Test Clear - Size: " << (vec1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "8) Test Clear - Empty: " << (vec1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Test Resize
    vec1.Resize(3);
    cout << "9) Test Resize - nuova size: " << (vec1.Size() == 3 ? "Corretto!" : "Errore!") << endl;

    // Test Front/Back dopo resize e inserimento
    vec1[0] = 10.5;
    vec1[1] = 20.5;
    vec1[2] = 30.5;
    cout << "10) Test Front: " << (vec1.Front() == 10.5 ? "Corretto!" : "Errore!") << endl;
    cout << "11) Test Back: " << (vec1.Back() == 30.5 ? "Corretto!" : "Errore!") << endl;

    // Test Map e Fold
    vec1.Map([](double& x) { x *= 2; });
    double somma = 0;
    somma = vec1.Fold<double>([](const double& x, const double& acc) { return acc + x; }, 0);
    cout << "12) Test Map/Fold - somma dopo Map: " << (somma == 123 ? "Corretto!" : "Errore!") << endl;

    // Test Traverse
    cout << "13) Test metodi Traverse:" << endl;

    cout << "PreOrder: ";
        vec1.PreOrderTraverse([](const double& x) { cout << x << " "; });
    cout << endl;

    cout << "PostOrder: ";
    vec1.PostOrderTraverse([](const double& x) { cout << x << " "; });
    cout << endl;

    cout << "Traverse: ";
    vec1.Traverse([](const double& x) { cout << x << " "; });
    cout << endl;

    try {
        vec1[5]; 
        cout << "14) Test accesso invalido: Errore!" << endl;
    }   catch(out_of_range&) {
    cout << "14) Test accesso invalido: Corretto!" << endl;
    }
}


void TestVectorString() {
    cout << "\n=== TEST VECTOR<STRING> ===" << endl;
    
    // Test costruttore
    Vector<string> vec1(5);
    cout << "1) Test size costruttore: " << (vec1.Size() == 5 ? "Corretto!" : "Errore!") << endl;
    
    // Test inserimento elementi
    vec1[0] = "Cane";
    vec1[1] = "Gatto";
    vec1[2] = "Pinguino";
    vec1[3] = "Squalo";
    vec1[4] = "Coccodrillo";
    cout << "2) Elementi inseriti: ";
    vec1.Map([](const string& x) { cout << x << " "; });
    cout << endl;

    // Test operatore di copia
    Vector<string> vec2 = vec1;
    cout << "3) Test operatore copia (==): " << (vec1 == vec2 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore move
    Vector<string> vec3(move(vec2));
    cout << "4) Test operatore move: " << (vec2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "5) Test uguaglianza dopo move (vec1 == vec3): " << (vec1 == vec3 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore disuguaglianza
    vec3[0] = "Modificato";
    cout << "6) Test disuguaglianza (!=): " << (vec1 != vec3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    vec1.Clear();
    cout << "7) Test Clear - Size: " << (vec1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "8) Test Clear - Empty: " << (vec1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Test Resize
    vec1.Resize(3);
    cout << "9) Test Resize - nuova size: " << (vec1.Size() == 3 ? "Corretto!" : "Errore!") << endl;

    // Test Front/Back dopo resize e inserimento
    vec1[0] = "Primo";
    vec1[1] = "Secondo";
    vec1[2] = "Terzo";
    cout << "10) Test Front: " << (vec1.Front() == "Primo" ? "Corretto!" : "Errore!") << endl;
    cout << "11) Test Back: " << (vec1.Back() == "Terzo" ? "Corretto!" : "Errore!") << endl;

    // Test Map e Fold
    vec1.Map([](string& x) { x += "_mod"; });

    string concatenato;

    concatenato = vec1.Fold<string>([](const string& x, const string& acc) { return acc + x; }, string());
    cout << "12) Test Map/Fold - concatenazione dopo Map: " 
              << (concatenato == "Primo_modSecondo_modTerzo_mod" ? "Corretto!" : "Errore!") << endl;

    // Test Traverse

    cout << "PreOrder: ";
    vec1.PreOrderTraverse([](const string& x) { cout << x << " "; });
    cout << endl;

    cout << "PostOrder: ";
    vec1.PostOrderTraverse([](const string& x) { cout << x << " "; });
    cout << endl;

    cout << "Traverse: ";
    vec1.Traverse([](const string& x) { cout << x << " "; });
    cout << endl;

    try {
        vec1[5]; 
        cout << "14) Test accesso invalido: Errore!" << endl;
    }   catch(out_of_range&) {
    cout << "14) Test accesso invalido: Corretto!" << endl;
    }
} 


void TestListInt() {
    cout << "\n=== TEST LIST<INT> ===" << endl;
    
    // Test costruttore e inserimenti
    List<int> list1;
    for(int i = 0; i < 5; i++) {
        list1.InsertAtBack(i + 1);
    }

    cout << "1) Test inserimenti: ";
    list1.Map([](const int& x) { cout << x << " "; });
    cout << endl;
    
    // Test Size dopo inserimenti
    cout << "2) Test size dopo inserimenti: " << (list1.Size() == 5 ? "Corretto!" : "Errore!") << endl;

    // Test operatore di copia
    List<int> list2 = list1;
    cout << "3) Test operatore copia (==): " << (list1 == list2 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore move
    List<int> list3(move(list2));
    cout << "4) Test operatore move: " << (list2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "5) Test uguaglianza dopo move (list1 == list3): " << (list1 == list3 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore disuguaglianza
    list3.InsertAtFront(100);
    cout << "6) Test disuguaglianza (!=): " << (list1 != list3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    list1.Clear();
    cout << "7) Test Clear - Size: " << (list1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "8) Test Clear - Empty: " << (list1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Test inserimenti Front/Back
    list1.InsertAtFront(10);
    list1.InsertAtBack(30);
    list1.InsertAtFront(5);
    cout << "9) Test Size dopo nuovi inserimenti: " << (list1.Size() == 3 ? "Corretto!" : "Errore!") << endl;

    // Test Front/Back
    cout << "10) Test Front: " << (list1.Front() == 5 ? "Corretto!" : "Errore!") << endl;
    cout << "11) Test Back: " << (list1.Back() == 30 ? "Corretto!" : "Errore!") << endl;

    // Test Map e Fold
    list1.Map([](int& x) { x *= 2; });
    int somma = 0;
    somma = list1.Fold<int>([](const int& x, const int& acc) { return acc + x; }, 0);
    cout << "12) Test Map/Fold - somma dopo Map: " << (somma == 90 ? "Corretto!" : "Errore!") << endl;

    cout <<"PreOrderMap"<<endl;
    list1.PreOrderMap([](int& x) { x += 1; });
    cout << "13) Test PreOrderMap - somma dopo PreOrderMap: " << (list1.Fold<int>([](const int& x, const int& acc) { return acc + x; }, 0) == 93 ? "Corretto!" : "Errore!") << endl;

    cout <<"PostOrderMap"<<endl;
    list1.PostOrderMap([](int& x) { x -= 1; });
    cout << "14) Test PostOrderMap - somma dopo PostOrderMap: " << (list1.Fold<int>([](const int& x, const int& acc) { return acc + x; }, 0) == 90 ? "Corretto!" : "Errore!") << endl;

    

  
    // Test Traverse 
    cout << "15) Test metodi Traverse:" << endl;

    cout << "PreOrder: ";
    list1.PreOrderTraverse([](const int& x) { cout << x << " "; });
    cout << endl;

    cout << "PostOrder: ";
    list1.PostOrderTraverse([](const int& x) { cout << x << " "; });
    cout << endl;

    cout << "Traverse: ";
    list1.Traverse([](const int& x) { cout << x << " "; });
    cout << endl;

    int frontVal = list1.FrontNRemove();
    int backVal = list1.BackNRemove();
    cout << "16) Test FrontNRemove: " << (frontVal == 10 ? "Corretto!" : "Errore!") << endl;
    cout << "17) Test BackNRemove: " << (backVal == 60 ? "Corretto!" : "Errore!") << endl;

    //Nuovo inserimento
    list1.InsertAtFront(3);
    list1.InsertAtBack(8);

    //Test rimozioni Front/Back
    cout << "Test RemoveBack e RemoveFront:" << endl;
    int front = list1.Front();
    int back = list1.Back();
    list1.RemoveFromFront();
    list1.RemoveFromBack();
    cout << "18) Test Front: " << (!list1.Exists(front) ? "Corretto!" : "Errore!") << endl;
    cout << "19) Test Back: " << (!list1.Exists(back) ? "Corretto!" : "Errore!") << endl;

}



void TestListDouble() {
    cout << "\n=== TEST LIST<DOUBLE> ===" << endl;
    
    // Test costruttore e inserimenti
    List<double> list1;
    for(int i = 0; i < 5; i++) {
        list1.InsertAtBack(i + 1.5);
    }
    cout << "1) Test inserimenti: ";
    list1.Map([](const double& x) { cout << x << " "; });
    cout << endl;
    
    // Test Size dopo inserimenti
    cout << "2) Test size dopo inserimenti: " << (list1.Size() == 5 ? "Corretto!" : "Errore!") << endl;

    // Test operatore di copia
    List<double> list2 = list1;
    cout << "3) Test operatore copia (==): " << (list1 == list2 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore move
    List<double> list3(move(list2));
    cout << "4) Test operatore move: " << (list2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "5) Test uguaglianza dopo move (list1 == list3): " << (list1 == list3 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore disuguaglianza
    list3.InsertAtFront(100.5);
    cout << "6) Test disuguaglianza (!=): " << (list1 != list3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    list1.Clear();
    cout << "7) Test Clear - Size: " << (list1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "8) Test Clear - Empty: " << (list1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Test inserimenti Front/Back
    list1.InsertAtFront(10.5);
    list1.InsertAtBack(30.5);
    list1.InsertAtFront(3.5);
    cout << "9) Test Size dopo nuovi inserimenti: " << (list1.Size() == 3 ? "Corretto!" : "Errore!") << endl;

    // Test Front/Back
    cout << "10) Test Front: " << (list1.Front() == 3.5 ? "Corretto!" : "Errore!") << endl;
    cout << "11) Test Back: " << (list1.Back() == 30.5 ? "Corretto!" : "Errore!") << endl;

    // Test Map e Fold
    list1.Map([](double& x) { x *= 2; });
    double somma = 0;
    somma = list1.Fold<double>([](const double& x, const double& acc) { return acc + x; }, 0);
    cout << "12) Test Map/Fold - somma dopo Map: " << (somma == 89 ? "Corretto!" : "Errore!") << endl;

    cout <<"PreOrderMap"<<endl;
    list1.PreOrderMap([](double& x) { x += 1; });
    cout << "13) Test PreOrderMap - somma dopo PreOrderMap: " << (list1.Fold<double>([](const double& x, const double& acc) { return acc + x; }, 0) == 92 ? "Corretto!" : "Errore!") << endl;

    cout <<"PostOrderMap"<<endl;
    list1.PostOrderMap([](double& x) { x -= 1; });
    cout << "14) Test PostOrderMap - somma dopo PostOrderMap: " << (list1.Fold<double>([](const double& x, const double& acc) { return acc + x; }, 0) == 89 ? "Corretto!" : "Errore!") << endl;


    //Test Traverse
    cout << "15) Test metodi Traverse:" << endl;

    cout << "PreOrder: ";
    list1.PreOrderTraverse([](const double& x) { cout << x << " "; });
    cout << endl;

    cout << "PostOrder: ";
    list1.PostOrderTraverse([](const double& x) { cout << x << " "; });
    cout << endl;

    cout << "Traverse: ";
    list1.Traverse([](const double& x) { cout << x << " "; });
    cout << endl;

    // Test rimozioni Front/Back
    double frontVal = list1.FrontNRemove();
    double backVal = list1.BackNRemove();
    cout << "16) Test FrontNRemove: " << (frontVal == 7 ? "Corretto!" : "Errore!") << endl;
    cout << "17) Test BackNRemove: " << (backVal == 61 ? "Corretto!" : "Errore!") << endl;


    //Nuovo inserimento
    cout << "Test inserimenti dopo rimozioni:" << endl;
    list1.InsertAtFront(3.5);
    list1.InsertAtBack(8.7);

    //Test rimozioni Front/Back
    cout << "Test RemoveBack e RemoveFront:" << endl;
    double front = list1.Front();
    double back = list1.Back();
    list1.RemoveFromFront();
    list1.RemoveFromBack();
    cout << "18) Test Front: " << (!list1.Exists(front) ? "Corretto!" : "Errore!") << endl;
    cout << "19) Test Back: " << (!list1.Exists(back) ? "Corretto!" : "Errore!") << endl;


}




void TestListString() {
    cout << "\n=== TEST LIST<STRING> ===" << endl;
    
    // Test costruttore e inserimenti
    List<string> list1;
    list1.InsertAtBack("Cane");
    list1.InsertAtBack("Gatto");
    list1.InsertAtBack("Pinguino");
    list1.InsertAtBack("Squalo");
    list1.InsertAtBack("Coccodrillo");
    cout << "1) Test inserimenti: ";
    list1.Map([](const string& x) { cout << x << " "; });
    cout << endl;
    
    // Test Size dopo inserimenti
    cout << "2) Test size dopo inserimenti: " << (list1.Size() == 5 ? "Corretto!" : "Errore!") << endl;

    // Test operatore di copia
    List<string> list2 = list1;
    cout << "3) Test operatore copia (==): " << (list1 == list2 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore move
    List<string> list3(move(list2));
    cout << "4) Test operatore move: " << (list2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "5) Test uguaglianza dopo move (list1 == list3): " << (list1 == list3 ? "Corretto!" : "Errore!") << endl;
    
    // Test operatore disuguaglianza
    list3.InsertAtFront("Modificato");
    cout << "6) Test disuguaglianza (!=): " << (list1 != list3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    list1.Clear();
    cout << "7) Test Clear - Size: " << (list1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "8) Test Clear - Empty: " << (list1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Test inserimenti Front/Back
    list1.InsertAtFront("Primo");
    list1.InsertAtBack("Ultimo");
    list1.InsertAtFront("Inizio");
    cout << "9) Test Size dopo nuovi inserimenti: " << (list1.Size() == 3 ? "Corretto!" : "Errore!") << endl;

    // Test Front/Back
    cout << "10) Test Front: " << (list1.Front() == "Inizio" ? "Corretto!" : "Errore!") << endl;
    cout << "11) Test Back: " << (list1.Back() == "Ultimo" ? "Corretto!" : "Errore!") << endl;

    // Test Map e Fold
    list1.Map([](string& x) { x += "_mod"; });
    string concatenato;
    concatenato = list1.Fold<string>([](const string& x, const string& acc) { return acc + x; }, string());
    cout << "12) Test Map/Fold - concatenazione dopo Map: " 
              << (concatenato == "Inizio_modPrimo_modUltimo_mod" ? "Corretto!" : "Errore!") << endl;

    // Test PreOrderMap
    cout << "PreOrderMap" << endl;
    list1.PreOrderMap([](string& x) { x += "_pre"; });
    concatenato = list1.Fold<string>([](const string& x, const string& acc) { return acc + x; }, string());
    cout << "13) Test PreOrderMap - concatenazione dopo PreOrderMap: " 
              << (concatenato == "Inizio_mod_prePrimo_mod_preUltimo_mod_pre" ? "Corretto!" : "Errore!") << endl;

    // Test PostOrderMap
    cout << "PostOrderMap" << endl;
    list1.PostOrderMap([](string& x) { x += "_post"; });
    concatenato = list1.Fold<string>([](const string& x, const string& acc) { return acc + x; }, string());
    cout << "14) Test PostOrderMap - concatenazione dopo PostOrderMap: " 
              << (concatenato == "Inizio_mod_pre_postPrimo_mod_pre_postUltimo_mod_pre_post" ? "Corretto!" : "Errore!") << endl;

    // Test Traverse 
    cout << "15) Test metodi Traverse:" << endl;

    cout << "PreOrder: ";
    list1.PreOrderTraverse([](const string& x) { cout << x << " "; });
    cout << endl;

    cout << "PostOrder: ";
    list1.PostOrderTraverse([](const string& x) { cout << x << " "; });
    cout << endl;

    cout << "Traverse: ";
    list1.Traverse([](const string& x) { cout << x << " "; });
    cout << endl;

    string frontVal = list1.FrontNRemove();
    string backVal = list1.BackNRemove();
    cout << "16) Test FrontNRemove: " << (frontVal == "Inizio_mod_pre_post" ? "Corretto!" : "Errore!") << endl;
    cout << "17) Test BackNRemove: " << (backVal == "Ultimo_mod_pre_post" ? "Corretto!" : "Errore!") << endl;

    // Nuovo inserimento
    cout << "Test inserimenti dopo rimozioni:" << endl;
    list1.InsertAtFront("NuovoFront");
    list1.InsertAtBack("NuovoBack");

    // Test rimozioni Front/Back
    cout << "Test RemoveBack e RemoveFront:" << endl;
    string front = list1.Front();
    string back = list1.Back();
    list1.RemoveFromFront();
    list1.RemoveFromBack();
    cout << "18) Test Front: " << (!list1.Exists(front) ? "Corretto!" : "Errore!") << endl;
    cout << "19) Test Back: " << (!list1.Exists(back) ? "Corretto!" : "Errore!") << endl;
}



void TestSetListInt() {

    cout << "\n=== TEST SET LIST<INT> ===" << endl;
    
    // Test costruttore e inserimenti
    SetLst<int> list1;
    cout << "1) Test inserimenti:\n";
    cout << "Inserimento 3: " << (list1.Insert(3) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 1: " << (list1.Insert(1) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 8: " << (list1.Insert(8) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 2: " << (list1.Insert(2) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 6: " << (list1.Insert(6) ? "Corretto!" : "Errore!") << endl;
    


    // Test Size dopo inserimenti
    cout << "3) Test size dopo inserimenti: " << (list1.Size() == 5 ? "Corretto!" : "Errore!") << endl;


    // Test inserimento duplicato
    cout << "4) Test inserimento duplicato (5): " << (!list1.Insert(2) ? "Corretto!" : "Errore!") << endl;


    // Test operatore di copia
    SetLst<int> list2 = list1;
    cout << "5) Test operatore copia (==): " << (list1 == list2 ? "Corretto!" : "Errore!") << endl;
    

    // Test operatore move
    SetLst<int> list3(move(list2));
    cout << "6) Test operatore move: " << (list2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "7) Test uguaglianza dopo move (list1 == list3): " << (list1 == list3 ? "Corretto!" : "Errore!") << endl;


    // Test Clear
    list1.Clear();
    cout << "8) Test Clear - Size: " << (list1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "9) Test Clear - Empty: " << (list1.Empty() ? "Corretto!" : "Errore!") << endl;


    // Test nuovi inserimenti e funzionalitÃ  set
    list1.Insert(10);
    list1.Insert(20);
    list1.Insert(30);
    

    // Test Exists
    cout << "10) Test Exists(20): " << (list1.Exists(20) ? "Corretto!" : "Errore!") << endl;
    cout << "11) Test Exists(40): " << (!list1.Exists(40) ? "Corretto!" : "Errore!") << endl;


    // Test Remove
    cout << "12) Test Remove(20): " << (list1.Remove(20) ? "Corretto!" : "Errore!") << endl;
    cout << "13) Test Remove elemento non esistente (40): " << (!list1.Remove(40) ? "Corretto!" : "Errore!") << endl;


   // Test Traverse
    cout << "14) Test metodi Traverse:" << endl;

    cout << "PreOrder: ";
    list1.PreOrderTraverse([](const int& x) { cout << x << " "; });
    cout << endl;

    cout << "PostOrder: ";
    list1.PostOrderTraverse([](const int& x) { cout << x << " "; });
    cout << endl;

    cout << "Traverse: ";
    list1.Traverse([](const int& x) { cout << x << " "; });
    cout << endl;

    
    // Test Min/Max
    list1.Insert(5);
    list1.Insert(20);
    list1.Insert(17);
    list1.Insert(14);
    list1.Insert(6);
    list1.Insert(7);
    list1.Insert(9);
    list1.Insert(11);
    list1.Insert(12);
    list1.Insert(15);
    list1.Insert(22);
    list1.Insert(25);
    cout << "15) Test Min: " << (list1.Min() == 5 ? "Corretto!" : "Errore!") << endl;
    cout << "16) Test Max: " << (list1.Max() == 30 ? "Corretto!" : "Errore!") << endl;

    // Test MinNRemove/MaxNRemove
    int minVal = list1.MinNRemove();
    int maxVal = list1.MaxNRemove();
    cout << "17) Test MinNRemove: " << (minVal == 5 ? "Corretto!" : "Errore!") << endl;
    cout << "18) Test MaxNRemove: " << (maxVal == 30 ? "Corretto!" : "Errore!") << endl;
    cout << "19) Test Size dopo MinNRemove e MaxNRemove: " << (list1.Size() == 12 ? "Corretto!" : "Errore!") << endl;

    // Test RemoveMin/RemoveMax
    list1.RemoveMin();
    cout << "20) Test RemoveMin - Size: " << (list1.Size() == 11 ? "Corretto!" : "Errore!") << endl;
    list1.RemoveMax();
    cout << "21) Test RemoveMax - Size: " << (list1.Size() == 10 ? "Corretto!" : "Errore!") << endl;

    // Test Map e Fold
    int somma = 0;
    somma = list1.Fold<int>([](const int& x, const int& acc) { return acc + x; }, 0);
    cout << "17) Test Fold - somma elementi: " << (somma == 137 ? "Corretto!" : "Errore!") << endl;

    // Test Predecessore/Successore 
    try {

        cout << "18) Test Predecessore(22): " << (list1.Predecessor(22) == 20 ? "Corretto!" : "Errore!") << endl;
    }   catch (const std::length_error&) {
        cout << "18) Test Predecessore(22): Errore!" << endl;
        }
    try {
        cout << "19) Test Successore(7): " << (list1.Successor(7) == 9 ? "Corretto!" : "Errore!") << endl;
    }   catch (const std::length_error&) {

        cout << "19) Test Successore(7): Errore!" << endl;
}


    // Test PredecessorNRemove/SuccessorNRemove
    int predVal = list1.PredecessorNRemove(22);
    int succVal = list1.SuccessorNRemove(11);
    cout << "20) Test PredecessorNRemove(22): " << (predVal == 20 ? "Corretto!" : "Errore!") << endl;   
    cout << "21) Test SuccessorNRemove(11): " << (succVal == 12 ? "Corretto!" : "Errore!") << endl;
    cout << "22) Test Size dopo PredecessorNRemove e SuccessorNRemove: " << (list1.Size() == 8 ? "Corretto!" : "Errore!") << endl;

    //Test PredecessorRemove/SuccessorRemove
    try {
        list1.RemovePredecessor(14);
        cout << "23) Test PredecessorRemove(14): Corretto!" << endl;
    } catch (const std::length_error&) {
        cout << "23) Test PredecessorRemove(14): Errore!" << endl;
    }
    try {
        list1.RemoveSuccessor(17);
        cout << "24) Test SuccessorRemove(17): Corretto!" << endl;
    } catch (const std::length_error&) {
        cout << "24) Test SuccessorRemove(17): Errore!" << endl;
}
}


void TestSetListDouble() {
    cout << "\n=== TEST SET LIST<DOUBLE> ===" << endl;

    // Test costruttore e inserimenti
    SetLst<double> list1;
    cout << "1) Test inserimenti:\n";
    cout << "Inserimento 3.5: " << (list1.Insert(3.5) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 1.2: " << (list1.Insert(1.2) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 8.4: " << (list1.Insert(8.4) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 2.7: " << (list1.Insert(2.7) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 6.6: " << (list1.Insert(6.6) ? "Corretto!" : "Errore!") << endl;

    // Test Size dopo inserimenti
    cout << "3) Test size dopo inserimenti: " << (list1.Size() == 5 ? "Corretto!" : "Errore!") << endl;

    // Test inserimento duplicato
    cout << "4) Test inserimento duplicato (3.5): " << (!list1.Insert(3.5) ? "Corretto!" : "Errore!") << endl;

    // Test operatore di copia
    SetLst<double> list2 = list1;
    cout << "5) Test operatore copia (==): " << (list1 == list2 ? "Corretto!" : "Errore!") << endl;

    // Test operatore move
    SetLst<double> list3(move(list2));
    cout << "6) Test operatore move: " << (list2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "7) Test uguaglianza dopo move (list1 == list3): " << (list1 == list3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    list1.Clear();
    cout << "8) Test Clear - Size: " << (list1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "9) Test Clear - Empty: " << (list1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Test inserimenti 
    list1.Insert(10.5);
    list1.Insert(20.5);
    list1.Insert(30.5);
    list1.Insert(5.5);
    list1.Insert(17.5);
    list1.Insert(14.5);
    list1.Insert(6.5);
    list1.Insert(7.5);
    list1.Insert(9.5);
    list1.Insert(11.5);
    list1.Insert(12.5);
    list1.Insert(15.5);
    list1.Insert(22.5);
    list1.Insert(25.5);

    // Test Exists
    cout << "10) Test Exists(20.5): " << (list1.Exists(20.5) ? "Corretto!" : "Errore!") << endl;
    cout << "11) Test Exists(40.5): " << (!list1.Exists(40.5) ? "Corretto!" : "Errore!") << endl;

    // Test Remove
    cout << "12) Test Remove(20.5): " << (list1.Remove(20.5) ? "Corretto!" : "Errore!") << endl;
    cout << "13) Test Remove elemento non esistente (40.5): " << (!list1.Remove(40.5) ? "Corretto!" : "Errore!") << endl;

    // Test Traverse
    cout << "14) Test metodi Traverse:" << endl;
    cout << "PreOrder: ";
    list1.PreOrderTraverse([](const double& x) { cout << x << " "; });
    cout << endl;
    cout << "PostOrder: ";
    list1.PostOrderTraverse([](const double& x) { cout << x << " "; });
    cout << endl;
    cout << "Traverse: ";
    list1.Traverse([](const double& x) { cout << x << " "; });
    cout << endl;

    // Test Min/Max
    list1.Insert(3.5);
    cout << "15) Test Min: " << (list1.Min() == 3.5? "Corretto!" : "Errore!") << endl;
    cout << "16) Test Max: " << (list1.Max() == 30.5 ? "Corretto!" : "Errore!") << endl;

    // Test MinNRemove/MaxNRemove
    double minVal = list1.MinNRemove();
    double maxVal = list1.MaxNRemove();
    cout << "17) Test MinNRemove: " << (minVal == 3.5 ? "Corretto!" : "Errore!") << endl;
    cout << "18) Test MaxNRemove: " << (maxVal == 30.5 ? "Corretto!" : "Errore!") << endl;
    cout << "19) Test Size dopo MinNRemove e MaxNRemove: " << (list1.Size() == 12 ? "Corretto!" : "Errore!") << endl;

    // Test RemoveMin/RemoveMax
    list1.RemoveMin();
    cout << "20) Test RemoveMin - Size: " << (list1.Size() == 11 ? "Corretto!" : "Errore!") << endl;
    list1.RemoveMax();
    cout << "21) Test RemoveMax - Size: " << (list1.Size() == 10 ? "Corretto!" : "Errore!") << endl;

    // Test Map e Fold
    double somma = 0;
    somma = list1.Fold<double>([](const double& x, const double& acc) { return acc + x; }, 0);
   
    cout << "22) Test Fold - somma elementi: " << (somma == 128 ? "Corretto!" : "Errore!") << endl;

    // Test Predecessore/Successore
    try {
        cout << "23) Test Predecessore(22.5): " << (list1.Predecessor(22.5) == 17.5 ? "Corretto!" : "Errore!") << endl;
    } catch (const std::length_error&) {
        cout << "23) Test Predecessore(22.5): Errore!" << endl;
    }
    try {
        cout << "24) Test Successore(7.5): " << (list1.Successor(7.5) == 9.5 ? "Corretto!" : "Errore!") << endl;
    } catch (const std::length_error&) {
        cout << "24) Test Successore(7.5): Errore!" << endl;
    }

    // Test PredecessorNRemove/SuccessorNRemove
    double predVal = list1.PredecessorNRemove(22.5);
    double succVal = list1.SuccessorNRemove(11.5);
    cout << "25) Test PredecessorNRemove(22.5): " << (predVal == 17.5 ? "Corretto!" : "Errore!") << endl;
    cout << "26) Test SuccessorNRemove(11.5): " << (succVal == 12.5 ? "Corretto!" : "Errore!") << endl;
    cout << "27) Test Size dopo PredecessorNRemove e SuccessorNRemove: " << (list1.Size() == 8 ? "Corretto!" : "Errore!") << endl;

    // Test PredecessorRemove/SuccessorRemove
    try {
        list1.RemovePredecessor(14.5);
        cout << "28) Test PredecessorRemove(14.5): Corretto!" << endl;
    } catch (const std::length_error&) {
        cout << "28) Test PredecessorRemove(14.5): Errore!" << endl;
    }
    try {
        list1.RemoveSuccessor(17.5);
        cout << "29) Test SuccessorRemove(17.5): Corretto!" << endl;
    } catch (const std::length_error&) {
        cout << "29) Test SuccessorRemove(17.5): Errore!" << endl;
    }
}






void TestSetListString() {
    cout << "\n=== TEST SET LIST<STRING>  ===" << endl;

    // Test costruttore e inserimenti
    SetLst<string> list1;
    string input[] = {"Cane", "Gatto", "Pinguino", "Squalo", "Coccodrillo"};
    cout << "1) Test inserimenti:\n";
    cout << "Inserimento 'Cane': " << (list1.Insert(input[0]) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 'Gatto': " << (list1.Insert(input[1]) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 'Pinguino': " << (list1.Insert(input[2]) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 'Squalo': " << (list1.Insert(input[3] )? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 'Coccodrillo': " << (list1.Insert(input[4]) ? "Corretto!" : "Errore!") << endl;

    // Test Size dopo inserimenti
    cout << "2) Test size dopo inserimenti: " << (list1.Size() == 5 ? "Corretto!" : "Errore!") << endl;

    // Test inserimento duplicato
    cout << "3) Test inserimento duplicato ('Cane'): " << (!list1.Insert(input[0]) ? "Corretto!" : "Errore!") << endl;

    // Test operatore di copia
    SetLst<string> list2 = list1;
    cout << "4) Test operatore copia (==): " << (list1 == list2 ? "Corretto!" : "Errore!") << endl;

    // Test operatore move
    SetLst<string> list3(move(list2));
    cout << "5) Test operatore move: " << (list2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "6) Test uguaglianza dopo move (list1 == list3): " << (list1 == list3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    list1.Clear();
    cout << "7) Test Clear - Size: " << (list1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "8) Test Clear - Empty: " << (list1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Clear e nuovi inserimenti
    list1.Clear();
    string newInputs[] = {"z", "m", "g", "l", "f", "e", "d", "c", "b", "a"};
    list1.Insert(newInputs[0]);
    list1.Insert(newInputs[1]);
    list1.Insert(newInputs[2]);
    list1.Insert(newInputs[3]);
    list1.Insert(newInputs[4]);
    list1.Insert(newInputs[5]);
    list1.Insert(newInputs[6]);
    list1.Insert(newInputs[7]);
    list1.Insert(newInputs[8]);
    list1.Insert(newInputs[9]);
 
    list1.Remove(newInputs[6]);

    // Test Exists
    cout << "9) Test Exists('g'): " << (list1.Exists("g") ? "Corretto!" : "Errore!") << endl;
    cout << "10) Test Exists('x'): " << (!list1.Exists("x") ? "Corretto!" : "Errore!") << endl;
    

    
    //Test Traverse
    cout << "11) Test metodi Traverse:" << endl;
    cout<< "Traverse:" << endl;
    list1.Traverse([](const string& x) { cout << x << " "; });
    cout << endl;
    cout << "PreOrder: ";
    list1.PreOrderTraverse([](const string& x) { cout << x << " "; });
    cout << endl;
    cout << "PostOrder: ";
    list1.PostOrderTraverse([](const string& x) { cout << x << " "; });
    cout << endl;


    // Test Predecessore/Successore
    cout << "12)Predecessore('f'): " << (list1.Predecessor("f") == "e" ? "Corretto!" : "Errore!") << endl;
    cout << "13)Successore('f'): " << (list1.Successor("f") == "g" ? "Corretto!" : "Errore!") << endl;

    // Test PredecessorNRemove/SuccessorNRemove
    try {
        string predVal = list1.PredecessorNRemove("l"); 
        cout << "14) PredecessorNRemove('l'): " << (predVal == "g" ? "Corretto!" : "Errore!") << endl;
    } catch (const std::length_error&) {
        cout << "15) PredecessorNRemove('l'): Errore!" << endl;
    }

    try {
        string succVal = list1.SuccessorNRemove("c");  
        cout << "16) SuccessorNRemove('c'): " << (succVal == "e" ? "Corretto!" : "Errore!") << endl;
    } catch (const std::length_error&) {
        cout << "17) SuccessorNRemove('c'): Errore!" << endl;
    }
    cout << "18) Size dopo PredecessorNRemove e SuccessorNRemove: " << (list1.Size() == 7 ? "Corretto!" : "Errore!") << endl;

    // Test PredecessorRemove/SuccessorRemove
    try {
        list1.RemovePredecessor("l"); 
        cout << "19) PredecessorRemove('l'): " << (!list1.Exists("f") ? "Corretto!" : "Errore!") << endl;
    } catch (const std::length_error&) {
        cout << "20) PredecessorRemove('l'): Errore!" << endl;
    }
    try {
        list1.RemoveSuccessor("l");   
        cout << "21) SuccessorRemove('l'): " << (!list1.Exists("m") ? "Corretto!" : "Errore!") << endl;
    } catch (const std::length_error&) {
        cout << "22) SuccessorRemove('l'): Errore!" << endl;
    }
    cout << "23) Size dopo PredecessorRemove e SuccessorRemove: " << (list1.Size() == 5 ? "Corretto!" : "Errore!") << endl;

    // Test Min/Max
    list1.Insert("a");
    cout << "24) Min: " << (list1.Min() == "a" ? "Corretto!" : "Errore!") << endl;
    cout << "25) Max: " << (list1.Max() == "z" ? "Corretto!" : "Errore!") << endl;

    // Test MinNRemove/MaxNRemove
    string minVal = list1.MinNRemove();
    string maxVal = list1.MaxNRemove();
    cout << "26) MinNRemove: " << (minVal == "a" ? "Corretto!" : "Errore!") << endl;
    cout << "27) MaxNRemove: " << (maxVal == "z" ? "Corretto!" : "Errore!") << endl;
    cout << "28) Size dopo MinNRemove e MaxNRemove: " << (list1.Size() == 3 ? "Corretto!" : "Errore!") << endl;

    // Test RemoveMin/RemoveMax
    list1.RemoveMin();
    cout << "29) RemoveMin - Size: " << (list1.Size() == 2 ? "Corretto!" : "Errore!") << endl;
    list1.RemoveMax();
    cout << "30) RemoveMax - Size: " << (list1.Size() == 1 ? "Corretto!" : "Errore!") << endl;

    // Test Fold
    string concatenato = list1.Fold<string>([](const string& x, const string& acc) { return acc + x; }, string());
    cout << "31) Fold - concatenazione elementi: " << (!concatenato.empty() ? "Corretto!" : "Errore!") << endl;
   
}
    



void TestSetVectorInt() {
    cout << "\n=== TEST SET VECTOR<INT> ===" << endl;

    // Test costruttore e inserimenti
    SetVec<int> vec1;
    cout << "1) Test inserimenti:\n";
    cout << "Inserimento 3: " << (vec1.Insert(3) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 1: " << (vec1.Insert(1) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 8: " << (vec1.Insert(8) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 2: " << (vec1.Insert(2) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 6: " << (vec1.Insert(6) ? "Corretto!" : "Errore!") << endl;

    // Test Size dopo inserimenti
    cout << "3) Test size dopo inserimenti: " << (vec1.Size() == 5 ? "Corretto!" : "Errore!") << endl;

    // Test inserimento duplicato
    cout << "4) Test inserimento duplicato (2): " << (!vec1.Insert(2) ? "Corretto!" : "Errore!") << endl;

    // Test operatore di copia
    SetVec<int> vec2 = vec1;
    cout << "5) Test operatore copia (==): " << (vec1 == vec2 ? "Corretto!" : "Errore!") << endl;

    // Test operatore move
    SetVec<int> vec3(move(vec2));
    cout << "6) Test operatore move: " << (vec2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "7) Test uguaglianza dopo move (vec1 == vec3): " << (vec1 == vec3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    vec1.Clear();
    cout << "8) Test Clear - Size: " << (vec1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "9) Test Clear - Empty: " << (vec1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Test nuovi inserimenti e funzionalitÃ  set
    vec1.Insert(10);
    vec1.Insert(20);
    vec1.Insert(30);

    // Test Exists
    cout << "10) Test Exists(20): " << (vec1.Exists(20) ? "Corretto!" : "Errore!") << endl;
    cout << "11) Test Exists(40): " << (!vec1.Exists(40) ? "Corretto!" : "Errore!") << endl;

    // Test Remove
    cout << "12) Test Remove(20): " << (vec1.Remove(20) ? "Corretto!" : "Errore!") << endl;
    cout << "13) Test Remove elemento non esistente (40): " << (!vec1.Remove(40) ? "Corretto!" : "Errore!") << endl;

    // Test Traverse
    cout << "14) Test metodi Traverse:" << endl;
    cout << "PreOrder: ";
    vec1.PreOrderTraverse([](const int& x) { cout << x << " "; });
    cout << endl;
    cout << "PostOrder: ";
    vec1.PostOrderTraverse([](const int& x) { cout << x << " "; });
    cout << endl;
    cout << "Traverse: ";
    vec1.Traverse([](const int& x) { cout << x << " "; });
    cout << endl;

    // Test Min/Max
    vec1.Insert(5);
    vec1.Insert(20);
    vec1.Insert(17);
    vec1.Insert(14);
    vec1.Insert(6);
    vec1.Insert(7);
    vec1.Insert(9);
    vec1.Insert(11);
    vec1.Insert(12);
    vec1.Insert(15);
    vec1.Insert(22);
    vec1.Insert(25);
    cout << "15) Test Min: " << (vec1.Min() == 5 ? "Corretto!" : "Errore!") << endl;
    cout << "16) Test Max: " << (vec1.Max() == 30 ? "Corretto!" : "Errore!") << endl;

    // Test MinNRemove/MaxNRemove
    int minVal = vec1.MinNRemove();
    int maxVal = vec1.MaxNRemove();
    cout << "17) Test MinNRemove: " << (minVal == 5 ? "Corretto!" : "Errore!") << endl;
    cout << "18) Test MaxNRemove: " << (maxVal == 30 ? "Corretto!" : "Errore!") << endl;
    cout << "19) Test Size dopo MinNRemove e MaxNRemove: " << (vec1.Size() == 12 ? "Corretto!" : "Errore!") << endl;

    // Test RemoveMin/RemoveMax
    vec1.RemoveMin();
    cout << "20) Test RemoveMin - Size: " << (vec1.Size() == 11 ? "Corretto!" : "Errore!") << endl;
    
    vec1.RemoveMax();
    cout << "21) Test RemoveMax - Size: " << (vec1.Size() == 10 ? "Corretto!" : "Errore!") << endl;

    // Test Map e Fold
    int somma = 0;
    somma = vec1.Fold<int>([](const int& x, const int& acc) { return acc + x; }, 0);
    cout << "22) Test Fold - somma elementi: " << (somma == 137 ? "Corretto!" : "Errore!") << endl;

    // Test Predecessore/Successore 
    try {
        cout << "23) Test Predecessore(25): " << (vec1.Predecessor(25) == 22 ? "Corretto!" : "Errore!") << endl;
    } catch (const std::length_error&) {
        cout << "23) Test Predecessore(25): Errore!" << endl;
    }
    try {
        cout << "24) Test Successore(6): " << (vec1.Successor(6) == 7 ? "Corretto!" : "Errore!") << endl;
    } catch (const std::length_error&) {
        cout << "24) Test Successore(6): Errore!" << endl;
    }

    // Test PredecessorNRemove/SuccessorNRemove
    int predVal = vec1.PredecessorNRemove(22);
    int succVal = vec1.SuccessorNRemove(11);
    cout << "25) Test PredecessorNRemove(22): " << (predVal == 20 ? "Corretto!" : "Errore!") << endl;   
    cout << "26) Test SuccessorNRemove(11): " << (succVal == 12 ? "Corretto!" : "Errore!") << endl;
    cout << "27) Test Size dopo PredecessorNRemove e SuccessorNRemove: " << (vec1.Size() == 8 ? "Corretto!" : "Errore!") << endl;

    // Test PredecessorRemove/SuccessorRemove
    try {
        vec1.RemovePredecessor(14);
        cout << "28) Test PredecessorRemove(14): Corretto!" << endl;
    } catch (const std::length_error&) {
        cout << "28) Test PredecessorRemove(14): Errore!" << endl;
    }
    try {
        vec1.RemoveSuccessor(17);
        cout << "29) Test SuccessorRemove(17): Corretto!" << endl;
    } catch (const std::length_error&) {
        cout << "29) Test SuccessorRemove(17): Errore!" << endl;
    }
}



void TestSetVectorDouble() {
    cout << "\n=== TEST SET VECTOR<DOUBLE> ===" << endl;

    // Test costruttore e inserimenti
    SetVec<double> vec1;
    cout << "1) Test inserimenti:\n";
    cout << "Inserimento 3.5: " << (vec1.Insert(3.5) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 1.2: " << (vec1.Insert(1.2) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 8.4: " << (vec1.Insert(8.4) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 2.7: " << (vec1.Insert(2.7) ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 6.6: " << (vec1.Insert(6.6) ? "Corretto!" : "Errore!") << endl;

    // Test Size dopo inserimenti
    cout << "2) Test size dopo inserimenti: " << (vec1.Size() == 5 ? "Corretto!" : "Errore!") << endl;

    // Test inserimento duplicato
    cout << "3) Test inserimento duplicato (3.5): " << (!vec1.Insert(3.5) ? "Corretto!" : "Errore!") << endl;

    // Test operatore di copia
    SetVec<double> vec2 = vec1;
    cout << "4) Test operatore copia (==): " << (vec1 == vec2 ? "Corretto!" : "Errore!") << endl;

    // Test operatore move
    SetVec<double> vec3(move(vec2));
    cout << "5) Test operatore move: " << (vec2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "6) Test uguaglianza dopo move (vec1 == vec3): " << (vec1 == vec3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    vec1.Clear();
    cout << "7) Test Clear - Size: " << (vec1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "8) Test Clear - Empty: " << (vec1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Test nuovi inserimenti e funzionalitÃ  set
    vec1.Insert(10.5);
    vec1.Insert(20.5);
    vec1.Insert(30.5);
    vec1.Insert(5.5);
    vec1.Insert(17.5);
    vec1.Insert(14.5);
    vec1.Insert(6.5);
    vec1.Insert(7.5);
    vec1.Insert(9.5);
    vec1.Insert(11.5);
    vec1.Insert(12.5);
    vec1.Insert(15.5);
    vec1.Insert(22.5);
    vec1.Insert(25.5);

    // Test Exists
    cout << "9) Test Exists(20.5): " << (vec1.Exists(20.5) ? "Corretto!" : "Errore!") << endl;
    cout << "10) Test Exists(40.5): " << (!vec1.Exists(40.5) ? "Corretto!" : "Errore!") << endl;

    // Test Remove
    cout << "11) Test Remove(20.5): " << (vec1.Remove(20.5) ? "Corretto!" : "Errore!") << endl;
    cout << "12) Test Remove elemento non esistente (40.5): " << (!vec1.Remove(40.5) ? "Corretto!" : "Errore!") << endl;

    // Test Traverse
    cout << "13) Test metodi Traverse:" << endl;
    cout << "PreOrder: ";
    vec1.PreOrderTraverse([](const double& x) { cout << x << " "; });
    cout << endl;
    cout << "PostOrder: ";
    vec1.PostOrderTraverse([](const double& x) { cout << x << " "; });
    cout << endl;
    cout << "Traverse: ";
    vec1.Traverse([](const double& x) { cout << x << " "; });
    cout << endl;

    // Test Min/Max
    vec1.Insert(3.5);
    cout << "14) Test Min: " << (vec1.Min() == 3.5 ? "Corretto!" : "Errore!") << endl;
    cout << "15) Test Max: " << (vec1.Max() == 30.5 ? "Corretto!" : "Errore!") << endl;

    // Test MinNRemove/MaxNRemove
    double minVal = vec1.MinNRemove();
    double maxVal = vec1.MaxNRemove();
    cout << "16) Test MinNRemove: " << (minVal == 3.5 ? "Corretto!" : "Errore!") << endl;
    cout << "17) Test MaxNRemove: " << (maxVal == 30.5 ? "Corretto!" : "Errore!") << endl;
    cout << "18) Test Size dopo MinNRemove e MaxNRemove: " << (vec1.Size() == 12 ? "Corretto!" : "Errore!") << endl;

    // Test RemoveMin/RemoveMax
    vec1.RemoveMin();
    cout << "19) Test RemoveMin - Size: " << (vec1.Size() == 11 ? "Corretto!" : "Errore!") << endl;
    vec1.RemoveMax();
    cout << "20) Test RemoveMax - Size: " << (vec1.Size() == 10 ? "Corretto!" : "Errore!") << endl;

    // Test Map e Fold
    double somma = 0;
    somma = vec1.Fold<double>([](const double& x, const double& acc) { return acc + x; }, 0);
    cout << "21) Test Fold - somma elementi: " << (somma == 128 ? "Corretto!" : "Errore!") << endl;

    // Test Predecessore/Successore
    try {
        cout << "22) Test Predecessore(25.5): " << (vec1.Predecessor(25.5) == 22.5 ? "Corretto!" : "Errore!") << endl;
    } catch (const std::length_error&) {
        cout << "22) Test Predecessore(25.5): Errore!" << endl;
    }
    try {
        cout << "23) Test Successore(6.5): " << (vec1.Successor(6.5) == 7.5 ? "Corretto!" : "Errore!") << endl;
    } catch (const std::length_error&) {
        cout << "23) Test Successore(6.5): Errore!" << endl;
    }

    // Test PredecessorNRemove/SuccessorNRemove
    double predVal = vec1.PredecessorNRemove(22.5);
    double succVal = vec1.SuccessorNRemove(11.5);
    cout << "24) Test PredecessorNRemove(22.5): " << (predVal == 17.5 ? "Corretto!" : "Errore!") << endl;
    cout << "25) Test SuccessorNRemove(11.5): " << (succVal == 12.5 ? "Corretto!" : "Errore!") << endl;
    cout << "26) Test Size dopo PredecessorNRemove e SuccessorNRemove: " << (vec1.Size() == 8 ? "Corretto!" : "Errore!") << endl;

    // Test PredecessorRemove/SuccessorRemove
    try {
        vec1.RemovePredecessor(14.5);
        cout << "27) Test PredecessorRemove(14.5): Corretto!" << endl;
    } catch (const std::length_error&) {
        cout << "27) Test PredecessorRemove(14.5): Errore!" << endl;
    }
    try {
        vec1.RemoveSuccessor(17.5);
        cout << "28) Test SuccessorRemove(17.5): Corretto!" << endl;
    } catch (const std::length_error&) {
        cout << "28) Test SuccessorRemove(17.5): Errore!" << endl;
    }
}


void TestSetVectorString() {
    cout << "\n=== TEST SET VECTOR<STRING>  ===" << endl;

    // Test costruttore e inserimenti
    SetVec<string> vec1;
    cout << "1) Test inserimenti:\n";
    cout << "Inserimento 'Cane': " << (vec1.Insert("Cane") ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 'Gatto': " << (vec1.Insert("Gatto") ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 'Pinguino': " << (vec1.Insert("Pinguino") ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 'Squalo': " << (vec1.Insert("Squalo") ? "Corretto!" : "Errore!") << endl;
    cout << "Inserimento 'Coccodrillo': " << (vec1.Insert("Coccodrillo") ? "Corretto!" : "Errore!") << endl;

    // Test Size dopo inserimenti
    cout << "2) Test size dopo inserimenti: " << (vec1.Size() == 5 ? "Corretto!" : "Errore!") << endl;

    // Test inserimento duplicato
    cout << "3) Test inserimento duplicato ('Cane'): " << (!vec1.Insert("Cane") ? "Corretto!" : "Errore!") << endl;

    // Test operatore di copia
    SetVec<string> vec2 = vec1;
    cout << "4) Test operatore copia (==): " << (vec1 == vec2 ? "Corretto!" : "Errore!") << endl;

    // Test operatore move
    SetVec<string> vec3(move(vec2));
    cout << "5) Test operatore move: " << (vec2.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "6) Test uguaglianza dopo move (vec1 == vec3): " << (vec1 == vec3 ? "Corretto!" : "Errore!") << endl;

    // Test Clear
    vec1.Clear();
    cout << "7) Test Clear - Size: " << (vec1.Size() == 0 ? "Corretto!" : "Errore!") << endl;
    cout << "8) Test Clear - Empty: " << (vec1.Empty() ? "Corretto!" : "Errore!") << endl;

    // Clear e nuovi inserimenti
    vec1.Clear();
    vec1.Insert("Anna");
    vec1.Insert("Bruno");
    vec1.Insert("Carlo");
    vec1.Insert("Dario");
    vec1.Insert("Elena");
    vec1.Insert("Franco");
    vec1.Insert("Giorgio");
    vec1.Insert("Luca");
    vec1.Insert("Marta");
    vec1.Insert("Zoe");



    // Test Exists
    cout << "9) Test Exists('Giorgio'): " << (vec1.Exists("Giorgio") ? "Corretto!" : "Errore!") << endl;
    cout << "10) Test Exists('Xavier'): " << (!vec1.Exists("Xavier") ? "Corretto!" : "Errore!") << endl;

    // Test Remove
    cout << "11) Test Remove('Dario'): " << (vec1.Remove("Dario") ? "Corretto!" : "Errore!") << endl;

    //Test Traverse
    cout << "12) Test metodi Traverse:" << endl;
    cout << "Traverse: ";
    vec1.Traverse([](const string& x) { cout << x << " "; });
    cout << endl;
    cout << "PreOrder: ";
    vec1.PreOrderTraverse([](const string& x) { cout << x << " "; });
    cout << endl;
    cout << "PostOrder: ";
    vec1.PostOrderTraverse([](const string& x) { cout << x << " "; });  
    cout << endl;




    // Test Predecessore/Successore
    cout << "13) Predecessore('Franco'): " << (vec1.Predecessor("Franco") == "Elena" ? "Corretto!" : "Errore!") << endl;
    cout << "14) Successore('Franco'): " << (vec1.Successor("Franco") == "Giorgio" ? "Corretto!" : "Errore!") << endl;

    // Test PredecessorNRemove/SuccessorNRemove
    string predVal = vec1.PredecessorNRemove("Luca");
    string succVal = vec1.SuccessorNRemove("Carlo");  
    cout << "15) PredecessorNRemove('Luca'): " << (predVal == "Giorgio" ? "Corretto!" : "Errore!") << endl;
    cout << "16) SuccessorNRemove('Carlo'): " << (succVal == "Elena" ? "Corretto!" : "Errore!") << endl;
    cout << "17)Size dopo PredecessorNRemove e SuccessorNRemove: " << (vec1.Size() == 7 ? "Corretto!" : "Errore!") << endl;

    // Test PredecessorRemove/SuccessorRemove
    vec1.RemovePredecessor("Luca"); 
    vec1.RemoveSuccessor("Luca");  
    cout << "18) PredecessorRemove('Luca'): " << (!vec1.Exists("Franco") ? "Corretto!" : "Errore!") << endl;
    cout << "19) SuccessorRemove('Luca'): " << (!vec1.Exists("Marta") ? "Corretto!" : "Errore!") << endl;
    cout << "20) Size dopo PredecessorRemove e SuccessorRemove: " << (vec1.Size() == 5 ? "Corretto!" : "Errore!") << endl;

    // Test Min/Max
    vec1.Insert("Aaron");
    cout << "21)Min: " << (vec1.Min() == "Aaron" ? "Corretto!" : "Errore!") << endl;
    cout << "22) Max: " << (vec1.Max() == "Zoe" ? "Corretto!" : "Errore!") << endl;

    // Test MinNRemove/MaxNRemove
    string minVal = vec1.MinNRemove();
    string maxVal = vec1.MaxNRemove();
    cout << "23) MinNRemove: " << (minVal == "Aaron" ? "Corretto!" : "Errore!") << endl;
    cout << "24) MaxNRemove: " << (maxVal == "Zoe" ? "Corretto!" : "Errore!") << endl;
    cout << "25) Size dopo MinNRemove e MaxNRemove: " << (vec1.Size() == 4 ? "Corretto!" : "Errore!") << endl;

    // Test RemoveMin/RemoveMax
    vec1.RemoveMin();
    cout << "26) RemoveMin - Size: " << (vec1.Size() == 3 ? "Corretto!" : "Errore!") << endl;
    vec1.RemoveMax();
    cout << "27)RemoveMax - Size: " << (vec1.Size() == 2 ? "Corretto!" : "Errore!") << endl;

    // Test Fold
    string concatenato = vec1.Fold<string>([](const string& x, const string& acc) { return acc + x; }, string());
    cout << "28) Fold - concatenazione elementi: " << (!concatenato.empty() ? "Corretto!" : "Errore!") << endl;

}



void TestHeapInt() {
    cout << "Begin of Heap<int> Test:" << endl;
    vector<int> vals = {4, 3, 1, 0, 2, 5, 0, 8, 10, 11, 7, 3, 9, 6};
    Vector<int> v(vals.size());
    for (ulong i = 0; i < vals.size(); i++) {
        v[i] = vals[i];
        cout << " " << (i+1) << " (0) Set of the linear container at index \"" << i << "\" with value \"" << vals[i] << "\": Correct!" << endl;
    }

    HeapVec<int> h1(v);

    cout << "1) Traverse - ";
    h1.PreOrderTraverse([](const int& val) { cout << val << " "; });
    cout << endl;

    cout << "2) Traverse in pre order - ";
    h1.PreOrderTraverse([](const int& val) { cout << val << " "; });
    cout << endl;

    cout << "3) Traverse in post order - ";
    h1.PostOrderTraverse([](const int& val) { cout << val << " "; });
    cout << endl;

    cout << "4) The structure is a heap: " << (h1.IsHeap() ? "Correct!" : "Error!") << endl;

    // Test operator==
    HeapVec<int> h2(v);
    cout << "5) Operator == " << ((h1 == h2) ? "Correct" : "Error") <<endl;

    // Test operator!=
    vector<int> vals2 = vals;
    vals2[0] = 100;
    Vector<int> v2(vals2.size());
    for (ulong i = 0; i < vals2.size(); i++) v2[i] = vals2[i];
    HeapVec<int> h3(v2);
    cout << "6) Operator != " << ((h1 != h3) ? "Correct" : "Error") <<endl;

    // Test copy constructor
    HeapVec<int> h4(h1);
    cout << "7) Copy constructor ==: " << ((h4 == h1) ? "Correct!" : "Error!") << endl;

    // Test move constructor
    HeapVec<int> h5(move(h4));
    cout << "8) Move constructor ==: " << ((h5 == h1) ? "Correct!" : "Error!") << endl;

    // Test copy assignment
    HeapVec<int> h6;
    h6 = h1;
    cout << "9) Copy assignment ==: " << ((h6 == h1) ? "Correct!" : "Error!") << endl;

    // Test move assignment
    HeapVec<int> h7;
    h7 = move(h6);
    cout << "10) Move assignment ==: " << ((h7 == h1) ? "Correct!" : "Error!") << endl;

    // Test Heapify
    h7.Heapify();
    cout << "11) IsHeap dopo Heapify: " << (h7.IsHeap() ? "Correct!" : "Error!") << endl;

    // Test Sort
    h7.Sort();
    cout << "12) Dopo Sort: ";
    for (ulong i = 0; i < h7.Size(); i++) cout << h7[i] << " ";
    cout << endl;

    // Map in pre order (nega i valori)
    HeapVec<int> h8(v);
    h8.PreOrderMap([](int& val) { val = -val; });
    cout << "13) Executing map in pre order - ";
    for (ulong i = 0; i < h8.Size(); i++) cout << h8[i] << " ";
    cout << endl;

    // Fold in pre order (somma valori)
    int sumPre = h8.PreOrderFold<int>([](const int& val, const int& acc) { return acc + val; }, 0);
    cout << "14) Executing fold in pre order - obtained value is \"" << sumPre << "\": Correct!" << endl;

    // Map in post order (nega i valori)
    HeapVec<int> h9(v);
    h9.PostOrderMap([](int& val) { val = -val; });
    cout << "15) Executing map in post order - ";
    for (ulong i = 0; i < h9.Size(); i++) cout << h9[i] << " ";
    cout << endl;

    // Fold in post order (somma valori)
    int sumPost = h9.PostOrderFold<int>([](const int& val, const int& acc) { return acc + val; }, 0);
    cout << "16) Executing fold in post order - obtained value is \"" << sumPost << "\": Correct!" << endl;
    
    // Test Clear
    h7.Clear();
    cout << "17) Dopo Clear - Empty: " << (h7.Empty() ? "Correct!" : "Error!") << " Size: " << h7.Size() << endl;

     // Test IsHeap su heap vuoto
     cout << "18) IsHeap su heap vuoto: " << (h7.IsHeap() ? "Correct!" : "Error!") << endl;

     // Test traverse su heap vuoto
      cout << "19) Traverse su heap vuoto: ";
      h7.PreOrderTraverse([](const int& val) { cout << val << " "; });
      cout << "(should be empty)" << endl;

     // Test Clear su heap vuoto
     h7.Clear();
     cout << "20) Dopo Clear su heap vuoto - Empty: " << (h7.Empty() ? "Correct!" : "Error!") << " Size: " << h7.Size() << endl;
     // Test Heapify su heap vuoto
     h7.Heapify();
     cout << "21) Dopo Heapify su heap vuoto - IsHeap: " << (h7.IsHeap() ? "Correct!" : "Error!") << endl;
    // Test Sort su heap vuoto
    h7.Sort();
    cout << "22) Dopo Sort su heap vuoto - Empty: " << (h7.Empty() ? "Correct!" : "Error!") << " Size: " << h7.Size() << endl;



    cout << "End of Heap<int> Test!" << endl;
}





void TestHeapDouble() {
    cout << "Begin of Heap<double> Test:" << endl;
    vector<double> vals = {4.5, 3.25, 1.125, 0, 2.25, 5.5, 0, 8.25, 10.5, 11.5, 7.25, 3.125, 9.5, 6.25};
    Vector<double> v(vals.size());
    for (ulong i = 0; i < vals.size(); i++) {
        v[i] = vals[i];
        cout << " " << (i+1) << " Set of the linear container at index \"" << i << "\" with value \"" << vals[i] << "\": Correct!" << endl;
    }

    HeapVec<double> h1(v);

    cout << "1) Traverse - ";
    h1.PreOrderTraverse([](const double& val) { cout << val << " "; });

    cout << endl;

    cout << "2) Traverse in pre order - ";
    h1.PreOrderTraverse([](const double& val) { cout << val << " "; });
    cout << endl;

    cout << "3) Traverse in post order - ";
    h1.PostOrderTraverse([](const double& val) { cout << val << " "; });
    cout << endl;

    cout << "4) The structure is a heap: " << (h1.IsHeap() ? "Correct!" : "Error!") << endl;

    // Test operator==
    HeapVec<double> h2(v);
    cout << "5)Operator ==" << ((h1 == h2) ? "Correct" : "Error") << endl;

    // Test operator!=
    vector<double> vals2 = vals;
    vals2[0] = 100.0;
    Vector<double> v2(vals2.size());
    for (ulong i = 0; i < vals2.size(); i++) v2[i] = vals2[i];
    HeapVec<double> h3(v2);
    cout << "6)Operator !=" << ((h1 != h3) ? "Correct" : "Error") << endl;

    // Test copy constructor
    HeapVec<double> h4(h1);
    cout << "7) Copy constructor ==: " << ((h4 == h1) ? "Correct!" : "Error!") << endl;

    // Test move constructor
    HeapVec<double> h5(move(h4));
    cout << "8) Move constructor ==: " << ((h5 == h1) ? "Correct!" : "Error!") << endl;

    // Test copy assignment
    HeapVec<double> h6;
    h6 = h1;
    cout << "9) Copy assignment ==: " << ((h6 == h1) ? "Correct!" : "Error!") << endl;

    // Test move assignment
    HeapVec<double> h7;
    h7 = move(h6);
    cout << "10) Move assignment ==: " << ((h7 == h1) ? "Correct!" : "Error!") << endl;

    // Test Heapify
    h7.Heapify();
    cout << "11) IsHeap dopo Heapify: " << (h7.IsHeap() ? "Correct!" : "Error!") << endl;

    // Test Sort
    h7.Sort();
    cout << "12) Dopo Sort: ";
    for (ulong i = 0; i < h7.Size(); i++) cout << h7[i] << " ";
    cout << endl;

    // Map in pre order (nega i valori)
    HeapVec<double> h8(v);
    h8.PreOrderMap([](double& val) { val = -val; });
    cout << "13) Executing map in pre order - ";
    for (ulong i = 0; i < h8.Size(); i++) cout << h8[i] << " ";
    cout << endl;

    // Fold in pre order (somma valori)
    double sumPre = h8.PreOrderFold<double>([](const double& val, const double& acc) { return acc + val; }, 0.0);
    cout << "14) Executing fold in pre order - obtained value is \"" << sumPre << "\": Correct!" << endl;

    // Map in post order (nega i valori)
    HeapVec<double> h9(v);
    h9.PostOrderMap([](double& val) { val = -val; });
    cout << "15) Executing map in post order - ";
    for (ulong i = 0; i < h9.Size(); i++) cout << h9[i] << " ";
    cout << endl;

    // Fold in post order (somma valori)
    double sumPost = h9.PostOrderFold<double>([](const double& val, const double& acc) { return acc + val; }, 0.0);
    cout << "16) Executing fold in post order - obtained value is \"" << sumPost << "\": Correct!" << endl;

    // Test Clear
    h7.Clear();
    cout << "17) Dopo Clear - Empty: " << (h7.Empty() ? "Correct!" : "Error!") << " Size: " << h7.Size() << endl;

    // Test IsHeap su heap vuoto
    cout << "18) IsHeap() after empty: " << (h7.IsHeap() ? "true" : "false") << " (expected true)" << endl;

    // Test traverse su heap vuoto
    cout << "19) PreOrderTraverse on empty: ";
    h7.PreOrderTraverse([](const int& val) { cout << val << " "; });
    cout << "(should be empty)" << endl;

    // Test Clear su heap vuoto
    h7.Clear();
    cout << "20) After Clear on empty - Size: " << h7.Size() << ", Empty: " << (h7.Empty() ? "true" : "false") << endl;
    //Test Heapify su heap vuoto
    h7.Heapify();
    cout << "21) After Heapify on empty - IsHeap: " << (h7.IsHeap() ? "true" : "false") << endl;
    // Test Sort su heap vuoto
    cout << "22) After Sort on empty - Size: " << h7.Size() << ", Empty: " << (h7.Empty() ? "true" : "false") << endl;

    cout << "End of Heap<double> Test!" << endl;
}





void TestHeapString() {
    cout << "Begin of Heap<string> Test:" << endl;
    vector<string> vals = {"E", "D", "B", "A", "C", "F", "A", "I", "K", "L", "H", "D", "J", "G"};
    Vector<string> v(vals.size());
    for (ulong i = 0; i < vals.size(); i++) {
        v[i] = vals[i];
        cout << " " << (i+1) << " Set of the linear container at index \"" << i << "\" with value \"" << vals[i] << "\": Correct!" << endl;
    }

    HeapVec<string> h1(v);

    cout << "1) Traverse - ";
    h1.PreOrderTraverse([](const string& val) { cout << val << " "; });
    cout << ": Correct!" << endl;

    cout << "2) Traverse in pre order - ";
    h1.PreOrderTraverse([](const string& val) { cout << val << " "; });
    cout << ": Correct!" << endl;

    cout << "3) Traverse in post order - ";
    h1.PostOrderTraverse([](const string& val) { cout << val << " "; });
    cout << ": Correct!" << endl;

    cout << "4) The structure is a heap: " << (h1.IsHeap() ? "Correct!" : "Error!") << endl;

    // Test operator==
    HeapVec<string> h2(v);
    cout << "5)Operator == " << ((h1 == h2) ? "Correct" : "Error") <<endl;

    // Test operator!=
    vector<string> vals2 = vals;
    vals2[0] = "Z";
    Vector<string> v2(vals2.size());
    for (ulong i = 0; i < vals2.size(); i++) v2[i] = vals2[i];
    HeapVec<string> h3(v2);
    cout << "6)Operator !=" << ((h1 != h3) ? "Correct" : "Error") <<endl;

    // Test copy constructor
    HeapVec<string> h4(h1);
    cout << "7) Copy constructor ==: " << ((h4 == h1) ? "Correct!" : "Error!") << endl;

    // Test move constructor
    HeapVec<string> h5(move(h4));
    cout << "8) Move constructor ==: " << ((h5 == h1) ? "Correct!" : "Error!") << endl;

    // Test copy assignment
    HeapVec<string> h6;
    h6 = h1;
    cout << "9) Copy assignment ==: " << ((h6 == h1) ? "Correct!" : "Error!") << endl;

    // Test move assignment
    HeapVec<string> h7;
    h7 = move(h6);
    cout << "10) Move assignment ==: " << ((h7 == h1) ? "Correct!" : "Error!") << endl;

    // Test Heapify
    h7.Heapify();
    cout << "11) IsHeap dopo Heapify: " << (h7.IsHeap() ? "Correct!" : "Error!") << endl;

    // Test Sort
    h7.Sort();
    cout << "12) Dopo Sort: ";
    for (ulong i = 0; i < h7.Size(); i++) cout << h7[i] << " ";
    cout << endl;

    // Map in pre order (aggiunge '*')
    HeapVec<string> h8(v);
    h8.PreOrderMap([](string& val) { val += "*"; });
    cout << "13) Executing map in pre order - ";
    for (ulong i = 0; i < h8.Size(); i++) cout << h8[i] << " ";
    cout << endl;

    // Fold in pre order (concatena stringhe)
    string concatPre = h8.PreOrderFold<string>([](const string& val, const string& acc) { return acc + val; }, string());
    cout << "14) Executing fold in pre order - obtained value is \"" << concatPre << "\": Correct!" << endl;

    // Map in post order (aggiunge '*')
    HeapVec<string> h9(v);
    h9.PostOrderMap([](string& val) { val += "*"; });
    cout << "15) Executing map in post order - ";
    for (ulong i = 0; i < h9.Size(); i++) cout << h9[i] << " ";
    cout << endl;

    // Fold in post order (concatena stringhe)
    string concatPost = h9.PostOrderFold<string>([](const string& val, const string& acc) { return acc + val; }, string());
    cout << "16) Executing fold in post order - obtained value is \"" << concatPost << "\": Correct!" << endl;

    // Test Clear
    h7.Clear();
    cout << "17) Dopo Clear - Empty: " << (h7.Empty() ? "Correct!" : "Error!") << " Size: " << h7.Size() << endl;

     // Test IsHeap su heap vuoto
     cout << "18) IsHeap() after empty: " << (h7.IsHeap() ? "true" : "false") << " (expected true)" << endl;

     // Test traverse su heap vuoto
     cout << "19) PreOrderTraverse on empty: ";
     h7.PreOrderTraverse([](const string& val) { cout << val << " "; });
     cout << "(should be empty)" << endl;

     // Test Clear su heap vuoto
      h7.Clear();
      cout << "20) After Clear on empty - Size: " << h7.Size() << ", Empty: " << (h7.Empty() ? "true" : "false") << endl;
     
     // Test Heapify su heap vuoto
     h7.Heapify();
     cout << "21) After Heapify on empty - Size: " << h7.Size() << ", Empty: " << (h7.Empty() ? "true" : "false") << endl;

      // Test Sort su heap vuoto
      cout << "22) After Sort on empty - Size: " << h7.Size() << ", Empty: " << (h7.Empty() ? "true" : "false") << endl;

     cout << "End of Heap<string> Test!" << endl;
}



void TestPQInt() {
  cout << "Begin of PQHeap<int> Test:" << endl;
  vector<int>  vals = {5,1,8,3,7,2,6,4,0};
  Vector<int>  v(vals.size());

  for(ulong i=0;i<vals.size();++i) {
    v[i]=vals[i];
  }

  PQHeap<int>  pq(v);

  // 1) Tip()
  int tip = pq.Tip();
  cout << "  1) Tip() test – got " << tip << " (expected 8): "
       << ((tip==8) ? "Correct" : "Error") << endl;

  // 2) RemoveTip() + Tip()
  pq.RemoveTip();
  int newTip = pq.Tip();
  cout << "  2) RemoveTip() & Tip() test – got " << newTip << " (expected 7): "
       << ((newTip==7) ? "Correct" : "Error") << endl;

  // 3) TipNRemove()
  int rem = pq.TipNRemove();
  cout << "  3) TipNRemove() test – got " << rem << " (expected 7): "
       << ((rem==7) ? "Correct" : "Error") << endl;

  // 4) Insert()
  pq.Insert(42);
  int tip42 = pq.Tip();
  cout << "  4) Insert(42) test – Tip()=" << tip42 << " (expected 42): "
       << ((tip42==42) ? "Correct" : "Error") << endl;

  // 5) Change()
  pq.Change(0,2);
  int tipCh = pq.Tip();
  cout << "  5) Change(0,2) test – Tip()=" << tipCh << " (expected 6): "
       << ((tipCh==6) ? "Correct" : "Error") << endl;


   // 6) Pre-order traverse (heap‐tree)
  cout << "  6) PreOrderTraverse – ";
  pq.PreOrderTraverse([](const int &val) { cout << val << " "; });
  cout << endl;

  // 7) Post-order traverse (heap‐tree)
  cout << "  7) PostOrderTraverse – ";
  pq.PostOrderTraverse([](const int &val) { cout << val << " "; });
  cout << endl;


  // 8) Fold in pre order (sum values)
  int sumPre = pq.PreOrderFold<int>([](const int &val, const int &acc) {
    return acc + val;
  }, 0);
  cout << "  8) PreOrderFold (sum) – " << sumPre << endl;


  // 9) Fold in post order (sum values)
  int sumPost = pq.PostOrderFold<int>([](const int &val, const int &acc) {
    return acc + val;
  }, 0);
  cout << " 9) PostOrderFold (sum) – " << sumPost << endl;

  // 10) Operator==
  PQHeap<int> pq2(pq);
  cout << " 10) Operator== – " << ((pq == pq2) ? "Correct!" : "Error!") << endl;


  // 11) Operator!=
  vector<int> vals2 = vals;
  vals2[0] = 100;
  Vector<int> v2(vals2.size());
  for(ulong i=0; i<vals2.size(); ++i) v2[i] = vals2[i];
  PQHeap<int> pq3(v2);
  cout << " 11) Operator!= – " << ((pq != pq3) ? "Correct!" : "Error!") << endl;

  // 12) Copy constructor
  PQHeap<int> pq4(pq);
  cout << " 12) Copy constructor == – " << ((pq4 == pq) ? "Correct!" : "Error!") << endl;
  // 13) Move constructor
  PQHeap<int> pq5(move(pq4));
  cout << " 13) Move constructor == – " << ((pq5 == pq) ? "Correct!" : "Error!") << endl;
  // 14) Copy assignment
  PQHeap<int> pq6;
  pq6 = pq;
  cout << " 14) Copy assignment == – " << ((pq6 == pq) ? "Correct!" : "Error!") << endl;
  // 15) Move assignment
  PQHeap<int> pq7;
  pq7 = move(pq6);
  cout << " 15) Move assignment == – " << ((pq7 == pq) ? "Correct!" : "Error!") << endl;

  // 16) Clear()/Empty()/Size()
  pq.Clear();
    bool empty = pq.Empty();
    ulong sz = pq.Size();
    cout << " 16) Clear()/Empty()/Size() – Empty(): " << empty
         << ", Size(): " << sz << endl;
  

  // 17) Resize(5)
  pq.Resize(5);
  cout << " 17) Resize(5) – Size(): " << pq.Size() << endl;

  // 18) Resize(2)
  pq.Resize(2);
  cout << " 18) Resize(2) – Size(): " << pq.Size() << endl;

  // 19) Resize(0)
  pq.Resize(0);
  cout << " 19) Resize(0) – Empty(): " << pq.Empty()
       << ", Size(): " << pq.Size() << endl;

     // 20) IsHeap() on empty
     cout << " 20) IsHeap() on empty – " << (pq.IsHeap() ? "Correct!" : "Error!") << endl;
     // 21) PreOrderTraverse on empty
     cout << " 21) PreOrderTraverse on empty – ";
     pq.PreOrderTraverse([](const int &val) { cout << val << " "; });
     cout << "(should be empty)" << endl;
     // 22) PostOrderTraverse on empty
     cout << " 22) PostOrderTraverse on empty – ";     
     pq.PostOrderTraverse([](const int &val) { cout << val << " "; });
     cout << "(should be empty)" << endl;
     // 23) Clear on empty
     pq.Clear();
     cout << " 23) After Clear on empty – Empty: " << pq.Empty() << ", Size: " << pq.Size() << endl;

     // 24) Tip on empty
     try {
       int tipEmpty = pq.Tip();
       cout << " 24) Tip on empty – got " << tipEmpty << " (should not happen)" << endl;
     } catch (const std::exception& e) {
       cout << " 24) Tip on empty – caught exception: " << e.what() << endl;
     }
     // 25) RemoveTip on empty
     try {
       pq.RemoveTip();
       cout << " 25) RemoveTip on empty – should not happen" << endl;
     } catch (const std::exception& e) {
       cout << " 25) RemoveTip on empty – caught exception: " << e.what() << endl;
     }


     // 26) TipNRemove on empty
     try {
       int tipNRemoveEmpty = pq.TipNRemove();
       cout << " 26) TipNRemove on empty – got " << tipNRemoveEmpty << " (should not happen)" << endl;
     } catch (const std::exception& e) {
       cout << " 26) TipNRemove on empty – caught exception: " << e.what() << endl;
     }


     // 27) Insert on empty
     pq.Insert(99);
     cout << " 27) Insert(99) on empty – Size: " << pq.Size() << ", Tip: " << pq.Tip() << endl;


  cout << "End of PQHeap<int> Test!" << endl << endl;
}




void TestPQDouble() {



     cout << "Begin of PQHeap<double> Test:" << endl;
     vector<double> vals = {5.5,1.1,8.8,3.3,7.7,2.2,6.6,4.4,0.0};
     Vector<double> v(vals.size());
     for(ulong i=0; i<vals.size(); ++i) v[i] = vals[i];
     PQHeap<double> pq(v);

     // 1) Tip()
     double tipD = pq.Tip();
     cout << "  1) Tip() test – got " << tipD << " (expected 8.8): "
       << ((tipD==8.8) ? "Correct" : "Error") << endl;

     // 2) RemoveTip() & Tip()
     pq.RemoveTip();
     double newTipD = pq.Tip();
     cout << "  2) RemoveTip() & Tip() – got " << newTipD << " (expected 7.7): "
       << ((newTipD==7.7) ? "Correct" : "Error") << endl;

     // 3) TipNRemove()
     double remD = pq.TipNRemove();
     cout << "  3) TipNRemove() test – got " << remD << " (expected 7.7): "
       << ((remD==7.7) ? "Correct" : "Error") << endl;

     // 4) Insert()
     pq.Insert(42.42);
     double tip42D = pq.Tip();
     cout << "  4) Insert(42.42) – Tip()=" << tip42D << " (expected 42.42): "
       << ((tip42D==42.42) ? "Correct" : "Error") << endl;

     // 5) Change()
     pq.Change(0,3.3);
     double tipChD = pq.Tip();
     cout << "  5) Change(0,3.3) – Tip()=" << tipChD << " (expected 6.6): "
       << ((tipChD==6.6) ? "Correct" : "Error") << endl;

     // 6) Pre-order traverse (heap‐tree)
     cout << "  6) PreOrderTraverse – ";
     pq.PreOrderTraverse([](const double &val){ cout << val << " "; });
     cout << endl;

     // 7) Post-order traverse (heap‐tree)
     cout << "  7) PostOrderTraverse – ";
     pq.PostOrderTraverse([](const double &val){ cout << val << " "; });
     cout << endl;


     // 8) Fold in pre order (sum values)
     double sumPreD = pq.PreOrderFold<double>(
    [](const double &val, const double &acc){ return acc + val; },
    0.0
     );
     cout << "  8) PreOrderFold (sum) – " << sumPreD << endl;


     // 11) Fold in post order (sum values)
     double sumPostD = pq.PostOrderFold<double>(
    [](const double &val, const double &acc){ return acc + val; },
    0.0
     );
     cout << " 9) PostOrderFold (sum) – " << sumPostD << endl;

      // 19) Operator==
      PQHeap<double> pq2(pq);
      cout << " 10) Operator== – " << ((pq == pq2) ? "Correct!" : "Error!") << endl;
      // 11) Operator!=
      vector<double> vals2 = vals;
      vals2[0] = 100.0;
      Vector<double> v2(vals2.size());
      for(ulong i=0; i<vals2.size(); ++i) v2[i] = vals2[i];
      PQHeap<double> pq3(v2);
      cout << " 11) Operator!= – " << ((pq != pq3) ? "Correct!" : "Error!") << endl;
      // 12) Copy constructor
      PQHeap<double> pq4(pq);
      cout << " 12) Copy constructor == – " << ((pq4 == pq) ? "Correct!" : "Error!") << endl;
      // 13) Move constructor
      PQHeap<double> pq5(move(pq4));
      cout << " 13) Move constructor == – " << ((pq5 == pq) ? "Correct!" : "Error!") << endl;
      // 14) Copy assignment
      PQHeap<double> pq6;
      pq6 = pq;
      cout << " 14) Copy assignment == – " << ((pq6 == pq) ? "Correct!" : "Error!") << endl;
      // 15) Move assignment
      PQHeap<double> pq7;
      pq7 = move(pq6);
      cout << " 15) Move assignment == – " << ((pq7 == pq) ? "Correct!" : "Error!") << endl;


     // 16) Clear()/Empty()/Size()
     pq.Clear();
     cout << " 16) Clear()/Empty()/Size() – Empty(): " << pq.Empty()
       << ", Size(): " << pq.Size() << endl;

     // 17) Resize(5)
     pq.Resize(5);
     cout << " 17) Resize(5) – Size(): " << pq.Size() << endl;

     // 18) Resize(2)
     pq.Resize(2);
     cout << " 18) Resize(2) – Size(): " << pq.Size() << endl;

     // 19) Resize(0)
     pq.Resize(0);
     cout << " 19) Resize(0) – Empty(): " << pq.Empty() << ", Size(): " << pq.Size() << endl;


 

     // 20) IsHeap() on empty
     cout << " 20) IsHeap() on empty – " << (pq.IsHeap() ? "Correct!" : "Error!") << endl;

     // 21) PreOrderTraverse on empty
     cout << " 21) PreOrderTraverse on empty – ";
     pq.PreOrderTraverse([](const double &val) { cout << val << " "; });
     cout << "(should be empty)" << endl;

     // 22) PostOrderTraverse on empty
     cout << " 22) PostOrderTraverse on empty – ";
     pq.PostOrderTraverse([](const double &val) { cout << val << " "; });
     cout << "(should be empty)" << endl;

    

     // 23) Clear on empty
     pq.Clear();
     cout << " 23) After Clear on empty – Empty: " << pq.Empty() << ", Size: " << pq.Size() << endl;

     // 24) Tip on empty
     try {
       double tipEmpty = pq.Tip();
       cout << " 24) Tip on empty – got " << tipEmpty << " (should not happen)" << endl;
     } catch (const std::exception& e) {
       cout << " 24) Tip on empty – caught exception: " << e.what() << endl;
     }

     // 25) RemoveTip on empty
     try {
       pq.RemoveTip();
       cout << " 25) RemoveTip on empty – should not happen" << endl;
     } catch (const std::exception& e) {
       cout << " 25) RemoveTip on empty – caught exception: " << e.what() << endl;
     }
     
     // 26) TipNRemove on empty
     try {
       double tipNRemoveEmpty = pq.TipNRemove();
       cout << " 26) TipNRemove on empty – got " << tipNRemoveEmpty << " (should not happen)" << endl;
     } catch (const std::exception& e) {
       cout << " 26) TipNRemove on empty – caught exception: " << e.what() << endl;
     }

     // 27) Insert on empty
     pq.Insert(99.99);
     cout << " 27) Insert(99.99) on empty – Size: " << pq.Size() << ", Tip: " << pq.Tip() << endl;
     cout << "End of PQHeap<double> Test!" << endl << endl;
}





void TestPQString() {
     

     cout << "Begin of PQHeap<string> Test:" << endl;
     vector<string> vals = {"E","D","B","A","C","F","A","I","K"};
     Vector<string> v(vals.size());
     for(ulong i=0; i<vals.size(); ++i) v[i] = vals[i];
     PQHeap<string> pq(v);

     // 1) Tip()
     string tipS = pq.Tip();
     cout << "  1) Tip() test – got \"" << tipS << "\" (expected \"K\"): "
       << ((tipS=="K") ? "Correct" : "Error") << endl;

     // 2) RemoveTip() & Tip()
     pq.RemoveTip();
     string newTipS = pq.Tip();
     cout << "  2) RemoveTip() & Tip() – got \"" << newTipS << "\" (expected \"I\"): "
       << ((newTipS=="I") ? "Correct" : "Error") << endl;

     // 3) TipNRemove()
     string remS = pq.TipNRemove();
     cout << "  3) TipNRemove() test – got \"" << remS << "\" (expected \"I\"): "
       << ((remS=="I") ? "Correct" : "Error") << endl;

     // 4) Insert()
     pq.Insert("Z");
     string tipZ = pq.Tip();
     cout << "  4) Insert(\"Z\") – Tip()=\"" << tipZ << "\" (expected \"Z\"): "
       << ((tipZ=="Z") ? "Correct" : "Error") << endl;

     // 5) Change()
     pq.Change(0,"B");
     string tipChS = pq.Tip();
     cout << "  5) Change(0,\"B\") – Tip()=\"" << tipChS << "\" (expected \"F\"): "
       << ((tipChS=="F") ? "Correct" : "Error") << endl;

     // 6) Pre-order traverse (heap‐tree)
     cout << "  6) PreOrderTraverse – ";
     pq.PreOrderTraverse([](const string &val){ cout << val << " "; });
     cout << endl;

     // 7) Post-order traverse (heap‐tree)
     cout << "  7) PostOrderTraverse – ";
     pq.PostOrderTraverse([](const string &val){ cout << val << " "; });
     cout << endl;



     // 8) Fold in pre order (concat values)
     string concatPreS = pq.PreOrderFold<string>(
    [](const string &val, const string &acc){ return acc + val; },
    string()
     );
     cout << "  8) PreOrderFold (concat) – \"" << concatPreS << "\"" << endl;

     // 11) Fold in post order (concat values)
     string concatPostS = pq.PostOrderFold<string>(
    [](const string &val, const string &acc){ return acc + val; },
    string()
     );
     cout << " 9) PostOrderFold (concat) – \"" << concatPostS << "\"" << endl;
     
      // 10) Operator==
      PQHeap<string> pq2(pq);
      cout << " 10) Operator== – " << ((pq == pq2) ? "Correct!" : "Error!") << endl;
      // 11) Operator!=
      vector<string> vals2 = vals;
      vals2[0] = "Z";
      Vector<string> v2(vals2.size());
      for(ulong i=0; i<vals2.size(); ++i) v2[i] = vals2[i];
      PQHeap<string> pq3(v2);
      cout << " 11) Operator!= – " << ((pq != pq3) ? "Correct!" : "Error!") << endl;
      // 12) Copy constructor
      PQHeap<string> pq4(pq);
      cout << " 12) Copy constructor == – " << ((pq4 == pq) ? "Correct!" : "Error!") << endl;
      // 13) Move constructor
      PQHeap<string> pq5(move(pq4));
      cout << " 13) Move constructor == – " << ((pq5 == pq) ? "Correct!" : "Error!") << endl;
      // 14) Copy assignment
      PQHeap<string> pq6;
      pq6 = pq;
      cout << " 14) Copy assignment == – " << ((pq6 == pq) ? "Correct!" : "Error!") << endl;
      // 15) Move assignment
      PQHeap<string> pq7;
      pq7 = move(pq6);
      cout << " 15) Move assignment == – " << ((pq7 == pq) ? "Correct!" : "Error!") << endl;


     // 16) Clear()/Empty()/Size()
     pq.Clear();
     cout << " 16) Clear()/Empty()/Size() – Empty(): " << pq.Empty()
       << ", Size(): " << pq.Size() << endl;

     // 17) Resize(5)
     pq.Resize(5);
     cout << " 17) Resize(5) – Size(): " << pq.Size() << endl;

     // 18) Resize(2)
     pq.Resize(2);
     cout << " 18) Resize(2) – Size(): " << pq.Size() << endl;

     // 19) Resize(0)
     pq.Resize(0);
     cout << " 19) Resize(0) – Empty(): " << pq.Empty() << ", Size(): " << pq.Size() << endl;

     // 29) IsHeap() on empty
     cout << " 29) IsHeap() on empty – " << (pq.IsHeap() ? "Correct!" : "Error!") << endl;
     // 21) PreOrderTraverse on empty
     cout << " 21) PreOrderTraverse on empty – ";
     pq.PreOrderTraverse([](const string &val) { cout << val << " "; });
     cout << "(should be empty)" << endl;
     // 22) PostOrderTraverse on empty
     cout << " 22) PostOrderTraverse on empty – ";
     pq.PostOrderTraverse([](const string &val) { cout << val << " "; });
     cout << "(should be empty)" << endl;
     
     // 23) Clear on empty
     pq.Clear();
     cout << " 23) After Clear on empty – Empty: " << pq.Empty() << ", Size: " << pq.Size() << endl;
     // 24) Tip on empty
     try {
       string tipEmpty = pq.Tip();
       cout << " 24) Tip on empty – got \"" << tipEmpty << "\" (should not happen)" << endl;
     } catch (const std::exception& e) {
       cout << " 24) Tip on empty – caught exception: " << e.what() << endl;
     }

     // 25) RemoveTip on empty
     try {
       pq.RemoveTip();
       cout << " 25) RemoveTip on empty – should not happen" << endl;
     } catch (const std::exception& e) {
       cout << " 25) RemoveTip on empty – caught exception: " << e.what() << endl;
     }

     // 26) TipNRemove on empty
     try {
       string tipNRemoveEmpty = pq.TipNRemove();
       cout << " 26) TipNRemove on empty – got \"" << tipNRemoveEmpty << "\" (should not happen)" << endl;
     } catch (const std::exception& e) {
       cout << " 26) TipNRemove on empty – caught exception: " << e.what() << endl;
     }

     // 27) Insert on empty
     pq.Insert("X");
     cout << " 27) Insert(\"X\") on empty – Size: " << pq.Size() << ", Tip: \"" << pq.Tip() << "\"" << endl;

     cout << "End of PQHeap<string> Test!" << endl << endl;

}







int mytest() {


    // Test Vector
    cout << "\n//////////////////// TEST VECTOR ////////////////////\n";
    TestVectorInt(); cout<<endl;
    TestVectorDouble(); cout<<endl;
    TestVectorString(); cout<<endl;

    // Test List
    cout << "\n//////////////////// TEST LIST ////////////////////\n";
    TestListInt();  cout<<endl;
    TestListDouble(); cout<<endl;
    TestListString(); cout<<endl;

    // Test SetList
    cout << "\n//////////////////// TEST SET LIST ////////////////////\n";
    TestSetListInt(); cout<<endl;
    TestSetListDouble(); cout<<endl;
    TestSetListString(); cout<<endl;

    // Test SetVector
    cout << "\n//////////////////// TEST SET VECTOR ////////////////////\n";
    TestSetVectorInt(); cout<<endl;
    TestSetVectorDouble(); cout<<endl;
    TestSetVectorString(); cout<<endl;

    //Test Heap
    cout << "\n//////////////////// TEST HEAP ////////////////////\n";
    TestHeapInt();    cout<<endl;
    TestHeapDouble(); cout<<endl;
    TestHeapString(); cout<<endl;
    // Test Priority Queue
    cout << "\n//////////////////// TEST PRIORITY QUEUE ////////////////////\n";
    TestPQInt();      cout<<endl;
    TestPQDouble();   cout<<endl;
    TestPQString();   cout<<endl;
    return 0;
}



