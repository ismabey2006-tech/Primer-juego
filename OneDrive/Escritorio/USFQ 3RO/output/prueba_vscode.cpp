#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

// ============================
// Clase del juego (POO)
// ============================
class JuegoAdivinanza {
private:
    int numeroSecreto;
    int intentos;
    int* puntuacion;       // puntero a entero (memoria dinamica)
    bool acertado;
    string mensaje;

public:
    JuegoAdivinanza() {
        numeroSecreto = (rand() % 100) + 1;
        intentos = 0;
        acertado = false;
        puntuacion = new int(100);
        mensaje = "Escribe un numero del 1 al 100 y presiona ENTER";
    }

    ~JuegoAdivinanza() {
        delete puntuacion;
    }

    void procesarIntento(int intento) {
        intentos++;

        if (intento < numeroSecreto) {
            mensaje = "Muy bajo. Intenta de nuevo.";
            restarPuntos(5);
        }
        else if (intento > numeroSecreto) {
            mensaje = "Muy alto. Intenta de nuevo.";
            restarPuntos(5);
        }
        else {
            acertado = true;
            mensaje = "Correcto! Lo lograste en " + to_string(intentos) +
                       " intentos. Puntuacion: " + to_string(*puntuacion);
        }
    }

    string getMensaje() const { return mensaje; }
    bool haAcertado() const { return acertado; }
    int getPuntuacion() const { return *puntuacion; }

private:
    void restarPuntos(int cantidad) {
        if (*puntuacion - cantidad > 0) {
            *puntuacion -= cantidad;
        } else {
            *puntuacion = 0;
        }
    }
};

// ============================
// Programa principal (SFML)
// ============================
int main() {
    srand(static_cast<unsigned int>(time(0)));

    // Crear ventana
    sf::RenderWindow window(sf::VideoMode(600, 400), "Adivina el Numero - C++ con SFML");
    window.setFramerateLimit(60);

    // Cargar fuente (debe estar en la misma carpeta que el .exe)
    sf::Font font;
if (!font.loadFromFile("PixelifySans-Regular.ttf")) {
        // Si no encuentra la fuente, no podemos seguir
        return -1;
    }

    // Crear el juego usando un puntero (memoria dinamica)
    JuegoAdivinanza* juego = new JuegoAdivinanza();

    // Texto del mensaje principal
    sf::Text textoMensaje;
    textoMensaje.setFont(font);
    textoMensaje.setCharacterSize(20);
    textoMensaje.setFillColor(sf::Color::White);
    textoMensaje.setPosition(30, 50);
    textoMensaje.setString(juego->getMensaje());

    // Texto del titulo
    sf::Text textoTitulo;
    textoTitulo.setFont(font);
    textoTitulo.setCharacterSize(28);
    textoTitulo.setFillColor(sf::Color::Yellow);
    textoTitulo.setStyle(sf::Text::Bold);
    textoTitulo.setPosition(30, 10);
    textoTitulo.setString("Adivina el Numero (1-100)");

    // Texto de lo que el usuario va escribiendo
    sf::Text textoInput;
    textoInput.setFont(font);
    textoInput.setCharacterSize(24);
    textoInput.setFillColor(sf::Color::Cyan);
    textoInput.setPosition(30, 150);

    // Caja de fondo para el input
    sf::RectangleShape cajaInput(sf::Vector2f(540, 40));
    cajaInput.setPosition(25, 145);
    cajaInput.setFillColor(sf::Color(40, 40, 40));
    cajaInput.setOutlineColor(sf::Color::White);
    cajaInput.setOutlineThickness(2);

    string entradaUsuario = "";

    // Bucle principal de la ventana
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            // Captura de texto escrito
            if (event.type == sf::Event::TextEntered && !juego->haAcertado()) {
                if (event.text.unicode >= '0' && event.text.unicode <= '9') {
                    if (entradaUsuario.size() < 3) {
                        entradaUsuario += static_cast<char>(event.text.unicode);
                    }
                }
                else if (event.text.unicode == 8 && !entradaUsuario.empty()) {
                    entradaUsuario.pop_back();
                }
            }

            // Al presionar Enter, procesamos el intento
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Enter && !entradaUsuario.empty() && !juego->haAcertado()) {
                    int numero = stoi(entradaUsuario);
                    juego->procesarIntento(numero);
                    entradaUsuario = "";
                }

                if (event.key.code == sf::Keyboard::R && juego->haAcertado()) {
                    delete juego;
                    juego = new JuegoAdivinanza();
                    entradaUsuario = "";
                }
            }
        }

        // Actualizar textos
        textoMensaje.setString(juego->getMensaje());
        textoInput.setString(entradaUsuario + "_");

        if (juego->haAcertado()) {
            textoMensaje.setFillColor(sf::Color::Green);
        } else {
            textoMensaje.setFillColor(sf::Color::White);
        }

        // Dibujar todo
        window.clear(sf::Color(20, 20, 30));
        window.draw(textoTitulo);
        window.draw(textoMensaje);

        if (!juego->haAcertado()) {
            window.draw(cajaInput);
            window.draw(textoInput);
        } else {
            sf::Text textoReiniciar;
            textoReiniciar.setFont(font);
            textoReiniciar.setCharacterSize(18);
            textoReiniciar.setFillColor(sf::Color(180, 180, 180));
            textoReiniciar.setPosition(30, 150);
            textoReiniciar.setString("Presiona R para jugar de nuevo");
            window.draw(textoReiniciar);
        }

        window.display();
    }

    delete juego;
    return 0;
}