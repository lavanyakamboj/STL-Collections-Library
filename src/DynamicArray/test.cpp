#include <iostream>
#include "./DynamicArray.h"

//----- constructor --

// int main()
// {
//     DynamicArray<int> arr;

//     std::cout << "Size: " << arr.size() << '\n';
//     std::cout << "Empty: " << arr.empty() << '\n';

//     return 0;
// }


//------Append
// int main()
// {
//     DynamicArray<int> arr;

//     arr.append(10);
//     arr.append(20);
//     arr.append(30);

//     arr.display();

//     std::cout << "Size: " << arr.size() << '\n';

//     return 0;
// }


//------Insert

// int main(){
//     DynamicArray<int> arr;
//     arr.append(10);
//     arr.append(30);
//     arr.insert(1, 20);
//     arr.display();
//     arr.insert(0, 5);
//     arr.display();
//     arr.insert(arr.size(), 40);
//     arr.display();
//     return 0;
// }


//----remove 
// int main(){
//     DynamicArray<int> arr;
//     arr.append(10);
//     arr.append(20);
//     arr.append(30);
//     arr.append(40);
//     arr.remove(0);
//     arr.display();
//     arr.remove(1);
//     arr.display();
//     arr.remove(arr.size() - 1);
//     arr.display();
//     return 0;
// }


// get 

// int main()
// {
//     DynamicArray<int> arr;

//     arr.append(100);
//     arr.append(200);
//     arr.append(300);

//     std::cout << arr.get(0) << '\n';
//     std::cout << arr.get(1) << '\n';
//     std::cout << arr.get(2) << '\n';

//     return 0;
// }

//CopyConstructor

// int main()
// {
//     DynamicArray<int> arr1;
//     arr1.append(10);
//     arr1.append(20);
//     arr1.append(30);
//     DynamicArray<int> arr2(arr1);
//     std::cout << "Original:\n";
//     arr1.display();
//     std::cout << "Copied:\n";
//     arr2.display();
//     arr1.remove(0);
//     std::cout << "\nAfter modifying original:\n";
//     arr1.display();
//     std::cout << "Copy should remain same:\n";
//     arr2.display();
//     return 0;
// }

//---Assignment

// int main()
// {
//     DynamicArray<int> arr1;

//     arr1.append(1);
//     arr1.append(2);
//     arr1.append(3);

//     DynamicArray<int> arr2;

//     arr2 = arr1;

//     std::cout << "Assigned Array:\n";

//     arr2.display();

//     arr1.remove(0);

//     std::cout << "\nOriginal:\n";

//     arr1.display();

//     std::cout << "Assigned Copy:\n";

//     arr2.display();

//     return 0;
// }


// resize -- 
// int main()
// {
//     DynamicArray<int> arr;
//     for (int i = 1; i <= 10; i++){
//         arr.append(i);
//     }
//     arr.display();
//     std::cout << "Size: " << arr.size() << '\n';
//     return 0;
// }

//TestString



// int main()
// {
//     DynamicArray<std::string> arr;

//     arr.append("ABGHD");
//     arr.append("BDSHBJSH");
//     arr.append("CHJEHBDWJH");

//     arr.display();

//     arr.insert(1, "XEDBW");

//     arr.display();

//     arr.remove(2);

//     arr.display();

//     return 0;
// }


//Destructor

// class Student
// {
// public:
//     Student(){
//         std::cout << "Constructor\n";
//     }

//     Student(const Student&){
//         std::cout << "Copy Constructor\n";
//     }

//     ~Student(){
//         std::cout << "Destructor\n";
//     }

//     friend std::ostream& operator<<(std::ostream& os,const Student&){
//         os << "Student";
//         return os;
//     }
// };

// int main(){{
//         DynamicArray<Student> arr;
//         Student s;
//         arr.append(s);
//         arr.append(s);

//         std::cout << "Leaving Scope...\n";
//     }
//     std::cout << "Program End\n";

//     return 0;
// }


//Stress

// int main()
// {
//     DynamicArray<int> arr;

//     for (int i = 0; i < 10000; i++)
//     {
//         arr.append(i);
//     }

//     std::cout << "Size: "
//               << arr.size()
//               << '\n';

//     std::cout << "First: "
//               << arr.get(0)
//               << '\n';

//     std::cout << "Last: "
//               << arr.get(9999)
//               << '\n';

//     return 0;
// }

//---------InvalidCases

int main(){
    DynamicArray<int> arr;
    arr.append(10);
    arr.insert(5, 100);
    arr.remove(10);
    std::cout << arr.get(20) << '\n';
    return 0;
}