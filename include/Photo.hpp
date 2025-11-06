#pragma once
#include <cstdint>
#include <string>
#include <iostream>

// Clasa pentru gestionarea unui buffer de pixeli in memorie dinamica
// Foloseste manual new[]/delete[] pentru a demonstra conceptele de copiere si mutare
class Photo {
private:
    int m_width;
    int m_height;
    std::string m_title;
    uint8_t* m_pixels; // buffer de marime width * height (alb-negru)

public:
    // Constructorul initializeaza membrii folosind lista de initializare
    // Aloca vectorul de pixeli in memoria dinamica
    Photo(int width, int height, std::string title, uint8_t fill = 0)
        : m_width(width), m_height(height), m_title(std::move(title)), m_pixels(nullptr)
    {
        std::cout << "[ctor] Create '" << m_title << "' (" << m_width << "x" << m_height << ")\n";
        if (m_width <= 0 || m_height <= 0) {
            throw std::runtime_error("Invalid photo size");
        }
        m_pixels = new uint8_t[static_cast<size_t>(m_width) * m_height];
        std::fill(m_pixels, m_pixels + (static_cast<size_t>(m_width) * m_height), fill);
    }

    // Functii de acces la datele private (getteri)
    int width() const noexcept { return m_width; }
    int height() const noexcept { return m_height; }
    const std::string& title() const noexcept { return m_title; }

    // Functii sigure pentru setarea si citirea pixelilor
    void setPixel(int x, int y, uint8_t value) {
        if (x < 0 || x >= m_width || y < 0 || y >= m_height) return;
        m_pixels[y * m_width + x] = value;
    }
    uint8_t getPixel(int x, int y) const {
        if (x < 0 || x >= m_width || y < 0 || y >= m_height) return 0;
        return m_pixels[y * m_width + x];
    }

    // Constructor de copiere (copiere profunda pentru evitarea erorilor de memorie)
    Photo(const Photo& other)
        : m_width(other.m_width),
          m_height(other.m_height),
          m_title(other.m_title + " (copy)"),
          m_pixels(nullptr)
    {
        std::cout << "[copy ctor] Deep-copy '" << other.m_title << "' -> '" << m_title << "'\n";
        if (other.m_pixels) {
            size_t n = static_cast<size_t>(m_width) * m_height;
            m_pixels = new uint8_t[n];
            std::copy(other.m_pixels, other.m_pixels + n, m_pixels);
        }
    }

    // Operator de atribuire prin copiere (copiere profunda)
    Photo& operator=(const Photo& other) {
        if (this == &other) return *this;
        std::cout << "[copy assign] '" << other.m_title << "' -> '" << m_title << "'\n";
        // Aloca buffer nou inainte de a sterge cel vechi pentru siguranta
        uint8_t* newBuf = nullptr;
        if (other.m_pixels) {
            size_t n = static_cast<size_t>(other.m_width) * other.m_height;
            newBuf = new uint8_t[n];
            std::copy(other.m_pixels, other.m_pixels + n, newBuf);
        }
        // Sterge bufferul vechi
        delete[] m_pixels;
        // Copiaza campurile
        m_width = other.m_width;
        m_height = other.m_height;
        m_title = other.m_title + " (copy)";
        m_pixels = newBuf;
        return *this;
    }

    // Constructor de mutare pentru a evita copierile costisitoare
    Photo(Photo&& other) noexcept
        : m_width(other.m_width),
          m_height(other.m_height),
          m_title(std::move(other.m_title) + " (moved)"),
          m_pixels(other.m_pixels)
    {
        std::cout << "[move ctor] Steal buffer of '" << m_title << "'\n";
        other.m_width = 0;
        other.m_height = 0;
        other.m_pixels = nullptr; // important so other's destructor won't free it
    }

    // Operator de atribuire prin mutare
    Photo& operator=(Photo&& other) noexcept {
        if (this == &other) return *this;
        std::cout << "[move assign] Transfer to '" << m_title << "'\n";
        // Sterge bufferul vechi
        delete[] m_pixels;
        // Preia datele celuilalt obiect
        m_width = other.m_width;
        m_height = other.m_height;
        m_title = std::move(other.m_title) + " (moved)";
        m_pixels = other.m_pixels;
        // Reseteaza obiectul sursa
        other.m_width = 0;
        other.m_height = 0;
        other.m_pixels = nullptr;
        return *this;
    }

    // Destructorul elibereaza memoria din heap
    ~Photo() {
        std::cout << "[dtor] Destroy '" << m_title << "'\n";
        delete[] m_pixels;
        m_pixels = nullptr;
    }

    // Functie ajutatoare pentru afisarea unei previzualizari reduse
    void printPreview(int step = 5) const {
        std::cout << "Preview '" << m_title << "':\n";
        for (int y = 0; y < m_height; y += step) {
            for (int x = 0; x < m_width; x += step) {
                uint8_t v = getPixel(x, y);
                char c = v > 200 ? '#' : v > 150 ? 'O' : v > 100 ? 'o' : v > 50 ? '.' : ' ';
                std::cout << c;
            }
            std::cout << "\n";
        }
    }
};
