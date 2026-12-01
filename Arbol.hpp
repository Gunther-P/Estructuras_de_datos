class Arbol
{
public:
    Arbol();
    ~Arbol();
    void insertar(Paciente* p);    
    Paciente* eliminar(int habitacion); 
    void dibujar();
    void mostrarApendicitis();        
    void mostrarHernias();             
    void mostrarInorden();               
    Paciente* menor(bool hernia);        
    Paciente* mayor(bool hernia);       
    int contarImpares();                 
    void mostrarHojas();                 
    void recoger(vector<Paciente*>& v);  
    void vaciar();
    int getNumPacientes();             

private:
    pnodoAbb raiz;
    int numPacientes;

    pnodoAbb insertar(pnodoAbb, Paciente*);
    pnodoAbb eliminar(pnodoAbb, int, Paciente*&);
    void inorden(pnodoAbb);
    void recoger(pnodoAbb, vector<Paciente*>&);
    int contarImpares(pnodoAbb);
    void hojas(pnodoAbb);
    void borrarNodos(pnodoAbb);
    int altura(pnodoAbb);
    void dibujarNodo(vector<string>& output, vector<string>& linkAbove, pnodoAbb nodo, int nivel, int minPos, char linkChar);
};

#endif // ARBOL_HPP
