#include <iostream>
#include <string>
using namespace std;

class User{

protected:
    string username;
    string password;

public:
    // Constructor
    User(string u, string p){
        username = u;
        password = p;
    }

    bool login(string u, striing p){
        return (username == u && password ==p);
    }

    void setUsername(string u){
        username = u;
    }

    void setPassword(string p){
        password = p;
    }

    string getUsername(){
        return username;
    }

/*    string getPassword(){
        return password;
    }
*/
    string getRole(){
        return "User";
    }

    void displayUser(){
        cout << "Username: " << username << endl;
        cout << "Role : " << getRole() << endl ;
    }


};