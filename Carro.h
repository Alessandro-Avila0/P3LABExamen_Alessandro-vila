#include <iostream>
#include <string>

using namespace std;

class Carro {
private:
    string tipo;
    string color;
    float saldo;
    bool pagado;
    int x, y;

public:

    Carro(string t = "", string c = "", float s = 0.0f)
        : tipo(t), color(c), saldo(s), pagado(false), x(-1), y(-1) {
    }

    ~Carro() {
    }

    bool pagar() {
        if (!pagado && saldo >= 5.0f) {
            pagado = true;
            saldo -= 5.0f;
            return true;
        }
        return false;
    }

    char representacion() const {

        if (tipo.empty()) return '-';
        return toupper(tipo[0]);
 }
    bool ingresarCarro(int posX, int posY) {
        if (x == -1 && y == -1) {
            x = posX;
            y = posY;
            return true;
        }
        return false;
    }

    void retirarCarro() {
        x = -1;
        y = -1;
    }
    string getTipo() const { 
        
        return tipo; 
    }
    string getColor() const {
        
        return color; 
    
    }
    float getSaldo() const {
        
        return saldo; 
    
    }
    bool getPagado() const {
        
        return pagado; 
    
    }
    int getX() const { 
        
        return x; 
    
    }
    int getY() const { 
        
        return y; 
    
    }

    void setTipo(string t) {
        
        tipo = t; 
    
    }
    void setColor(string c) { 
        
        color = c; 
    
    }
    void setSaldo(float s) {
        
        saldo = s; 
    
    }
    void setPagado(bool p) { 
        
        pagado = p; 
    
    }
    void setPosicion(int posX, int posY) {
        
        x = posX; y = posY;
    
    }

    void mostrarInfo() const {
        cout << tipo << " - Color: " << color << " - Saldo: " << saldo
            << " - Pago: " << (pagado ? "Si" : "No");
    }
};


