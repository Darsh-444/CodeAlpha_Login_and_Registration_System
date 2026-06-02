#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// دالة تسجيل حساب جديد وحفظه في الملف
void registerUser()
{
    string username, password;
    cout << "\n--- Register New Account ---" << endl;
    cout << "Enter Username : ";
    cin >> username;
    cout << "Enter Password : ";
    cin >> password;
    
    ofstream myFile("data.txt", ios::app);

    if(myFile.is_open())
    {
        // كتابة الاسم والباسوورد وبينهما مسافة ثم سطر جديد
        myFile << username << " " << password << endl;
        myFile.close();

        cout << "Successfully saved to file\n";
    }
    else {
        cout << "Error: Could not open the file!\n";
    }
}

// دالة تسجيل الدخول والتحقق من البيانات داخل الملف
void loginUser()
{
    string username, password;
    cout << "\n--- Login ---" << endl;
    cout << "Enter Username : ";
    cin >> username;
    cout << "Enter Password : ";
    cin >> password;

    ifstream myFile("data.txt");

    if (myFile.is_open())
    {
        string fileUser, filePass;
        bool success = false;

        // قراءة الملف سطر بوسطر (كلمة بكلمة) حتى ينتهي الملف
        while (myFile >> fileUser >> filePass)
        {
            // المقارنة بين ما كتبه المستخدم وما هو مخزن داخل السطر الحالي في الملف
            if (fileUser == username && filePass == password)
            {
                success = true;
                break;
            }
        }
        
        myFile.close();

        
        if (success) {
            cout << "Login Successful! Welcome back \n";
        } else {
            cout << "Error: Invalid username or password!\n";
        }
    }
    else
    {
        //  هذه الرسالة إذا لم يتم إنشاء الملف بعد
        cout << "Error: No registered accounts found. Please register first!\n";
    }
}

int main() 
{
    int choice;

    // عرض قائمة الخيارات للمستخدم
    cout << "======================================" << endl;
    cout << "  Login & Registration System Menu   " << endl;
    cout << "======================================" << endl;
    cout << "1. Register (Create a new account)" << endl;
    cout << "2. Login (Access your account)" << endl;
    cout << "3. Exit" << endl;
    cout << "Enter your choice (1-3): ";
    cin >> choice;

    switch (choice) 
    {
        case 1:
            registerUser(); // استدعاء دالة التسجيل
            break;
        case 2:
            loginUser();    // استدعاء دالة تسجيل الدخول
            break;
        case 3:
            cout << "Thank you for using our system. Goodbye " << endl;
            break;
        default:
            cout << "Invalid choice! Please run the program again and select 1, 2, or 3." << endl;
    }

    return 0;
}