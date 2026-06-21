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
// Programa principal (SFML 3.x)
// ============================
int main() {
    srand(static_cast<unsigned int>(time(0)));

    // Crear ventana (SFML 3: VideoMode recibe un Vector2u)
    sf::RenderWindow window(sf::VideoMode({600u, 400u}), "Adivina el Numero - C++ con SFML");
    window.setFramerateLimit(60);

    // Cargar fuente (SFML 3: el metodo se llama openFromFile)
    sf::Font font;
    if (!font.openFromFile("PixelifySans-Regular.ttf")) {
        return -1;
    }

    // Crear el juego usando un puntero (memoria dinamica)
    JuegoAdivinanza* juego = new JuegoAdivinanza();

    // Texto del mensaje principal (SFML 3: Text necesita la fuente en el constructor)
    sf::Text textoMensaje(font);
    textoMensaje.setCharacterSize(20);
    textoMensaje.setFillColor(sf::Color::White);
    textoMensaje.setPosition({30.f, 50.f});
    textoMensaje.setString(juego->getMensaje());

    // Texto del titulo
    sf::Text textoTitulo(font);
    textoTitulo.setCharacterSize(28);
    textoTitulo.setFillColor(sf::Color::Yellow);
    textoTitulo.setStyle(sf::Text::Bold);
    textoTitulo.setPosition({30.f, 10.f});
    textoTitulo.setString("Adivina el Numero (1-100)");

    // Texto de lo que el usuario va escribiendo
    sf::Text textoInput(font);
    textoInput.setCharacterSize(24);
    textoInput.setFillColor(sf::Color::Cyan);
    textoInput.setPosition({30.f, 150.f});

    // Texto de "presiona R para reiniciar"
    sf::Text textoReiniciar(font);
    textoReiniciar.setCharacterSize(18);
    textoReiniciar.setFillColor(sf::Color(180, 180, 180));
    textoReiniciar.setPosition({30.f, 150.f});
    textoReiniciar.setString("Presiona R para jugar de nuevo");

    // Caja de fondo para el input
    sf::RectangleShape cajaInput(sf::Vector2f(540.f, 40.f));
    cajaInput.setPosition({25.f, 145.f});
    cajaInput.setFillColor(sf::Color(40, 40, 40));
    cajaInput.setOutlineColor(sf::Color::White);
    cajaInput.setOutlineThickness(2);

    string entradaUsuario = "";

    // Bucle principal de la ventana (SFML 3: nuevo sistema de eventos)
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Captura de texto escrito
            if (const auto* textEvent = event->getIf<sf::Event::TextEntered>()) {
                if (!juego->haAcertado()) {
                    if (textEvent->unicode >= '0' && textEvent->unicode <= '9') {
                        if (entradaUsuario.size() < 3) {
                            entradaUsuario += static_cast<char>(textEvent->unicode);
                        }
                    }
                    else if (textEvent->unicode == 8 && !entradaUsuario.empty()) {
                        entradaUsuario.pop_back();
                    }
                }
            }

            // Captura de teclas especiales (Enter, R)
            if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
                if (keyEvent->code == sf::Keyboard::Key::Enter && !entradaUsuario.empty() && !juego->haAcertado()) {
                    int numero = stoi(entradaUsuario);
                    juego->procesarIntento(numero);
                    entradaUsuario = "";
                }

                if (keyEvent->code == sf::Keyboard::Key::R && juego->haAcertado()) {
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
            window.draw(textoReiniciar);
        }

        window.display();
    }

    delete juego;
    return 0;
}