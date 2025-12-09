#include <iostream>
using namespace std;

class AuthenticationResult {
    bool _c_is_authenticated;
    string _c_username;
public:
    AuthenticationResult(bool c_is_authenticated, string c_username = "unauthenticated_user") : _c_is_authenticated(c_is_authenticated), _c_username(c_username) {}
    bool get_c_is_authenticated() const {
        return _c_is_authenticated;
    }
    string get_c_username() const {
        return _c_username;
    }
};

// Ist ein Interface
// Es enthält nur rein virtuelle Methoden
// Es definiert eine Schnittstelle, aber keine Implementierung
// Klassen, die dieses Interface implementieren, müssen authenticate() bereitstellen
class IAuthenticationProcedure {
public:
    virtual AuthenticationResult authenticate() = 0;
};

// Das ist Dependency Inversion Principle (DIP)
// High-Level-Module (z. B. Client) sollen nicht von Low-Level-Modulen (z. B. MockAuthentication) abhängen.
// Beide sollen von Abstraktionen (Interfaces) abhängen.
class Client {
    IAuthenticationProcedure *_authentication_procedure;
public:
    void set_authentication_procedure(IAuthenticationProcedure *p) {
        _authentication_procedure = p;
    }

    void execute() {
        // Ich darf keine nicht-const Methode auf ein const-Objekt aufrufen!“
        const AuthenticationResult ar = _authentication_procedure->authenticate();

        if(ar.get_c_is_authenticated()) {
            cout << "Das Programm wird ausgeführt für " << ar.get_c_username() << "." << endl;
        } else {
            cout << "Das Programm konnte nicht ausgeführt werden." << endl;
        }
    }
};

class MockAuthentication : public IAuthenticationProcedure {
public:
    MockAuthentication() {}

    AuthenticationResult authenticate() override {
        return AuthenticationResult(true, "Default");
    }
};

class UsernamePassword : public IAuthenticationProcedure {
public:
    UsernamePassword() {}

    AuthenticationResult authenticate() override {
        string name;
        string pw;

        cout << "Username:" << endl;
        cin >> name;

        cout << "Password:" << endl;
        cin >> pw;

        if(name == pw) {
            return AuthenticationResult(true, name);
        } else {
            return AuthenticationResult(false);
        }
    }
};

class Certificate : public IAuthenticationProcedure {
public:    
    Certificate() {}

    AuthenticationResult authenticate() override {
        string zertifikatsaussteller;
        
        cout << "Zertifikatsaussteller: " << endl;
        cin >> zertifikatsaussteller;

        if(zertifikatsaussteller == "hs-esslingen") {
            return AuthenticationResult(true, "certificate.owner");
        } else {
            return AuthenticationResult(false);
        }
    }
};

int main(int argc, char* argv[]) {
    Client client;

    cout << "Authentifizierung über das Authentifizierungsverfahren Mock Authentication" << endl;
    IAuthenticationProcedure* mock_authentication = new MockAuthentication();
    client.set_authentication_procedure(mock_authentication);
    client.execute();

    cout << "Authentifizierung über das Authentifizierungsverfahren Username Password" << endl;
    IAuthenticationProcedure* username_password = new UsernamePassword();
    client.set_authentication_procedure(username_password);
    client.execute();

    cout << "Authentifizierung über das Authentifizierungsverfahren Zertifikat" << endl;
    IAuthenticationProcedure* certificate = new Certificate();
    client.set_authentication_procedure(certificate);
    client.execute();
    return 0;
}

