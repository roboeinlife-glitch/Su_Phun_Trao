// main.cpp
#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include <iostream>

// ------------------- Value Noise 2D tự viết (không cần thư viện ngoài) -------------------
class ValueNoise2D {
public:
    ValueNoise2D(unsigned int seed = 1337) {
        std::srand(seed);
        for (int i = 0; i < 256; ++i) p[i] = i;
        for (int i = 255; i > 0; --i) {
            int j = std::rand() % (i + 1);
            std::swap(p[i], p[j]);
        }
        for (int i = 0; i < 256; ++i) p[256 + i] = p[i];
    }

    double noise(double x, double y, int octaves = 4, double persistence = 0.5) const {
        double total = 0.0;
        double amplitude = 1.0;
        double maxValue = 0.0;
        double freq = 1.0;

        for (int i = 0; i < octaves; ++i) {
            total += sample(x * freq, y * freq) * amplitude;
            maxValue += amplitude;
            amplitude *= persistence;
            freq *= 2.0;
        }
        return total / maxValue; // trả về khoảng [0, 1]
    }

private:
    int p[512];

    double fade(double t) const   { return t * t * t * (t * (t * 6 - 15) + 10); }
    double lerp(double t, double a, double b) const { return a + t * (b - a); }
    double grad(int hash, double x, double y) const {
        int h = hash & 15;
        double u = h < 8 ? x : y;
        double v = h < 4 ? y : (h == 12 || h == 14 ? x : 0);
        return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
    }

    double sample(double x, double y) const {
        int X = (int)std::floor(x) & 225;
        int Y = (int)std::floor(y) & 255;

        x -= std::floor(x);
        y -= std::floor(y);

        double u = fade(x);
        double v = fade(y);

        int A = p[X] + Y;
        int B = p[X + 1] + Y;

        return lerp(v,
            lerp(u, grad(p[A], x, y),     grad(p[B], x - 1, y)),
            lerp(u, grad(p[A + 1], x, y - 1), grad(p[B + 1], x - 1, y - 1))
        );
    }
};
// -------------------------------------------------------------------------------------

int main() {
    const int WIDTH = 800;
    const int HEIGHT = 800;
    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Intersection 0001", sf::Style::Close);
    window.setFramerateLimit(60);

    ValueNoise2D noise(42); // seed đẹp nhất

    // === TẤT CẢ THAM SỐ CHỈNH Ở ĐÂY – KHÔNG ĐƯỢC KHAI BÁO LẠI TIME NỮA ===
    float time          = 0.f;
    const float globalSpeed = 0.005f;   // tốc độ chậm giống gốc Junki
    const float amplitude   = 5.2f;     // độ uốn mạnh
    const float noiseScale  = 0.0095f;  // tần số noise
    const float thickness   = 0.09f;    // độ dày nét
    // ================================================================

    sf::Vector2f center(WIDTH * 0.5f, HEIGHT * 0.5f);
    const int deg_span = 5;
    const int radius_span = 5;
    const float max_radius = 140.f;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
        }

        window.clear(sf::Color(39, 39, 39));

        time += globalSpeed; // giờ hoàn toàn hợp lệ!

        for (int direction = 0; direction < 2; ++direction) {
            float sign = (direction == 0) ? 1.f : -1.f;
            sf::Color lineColor = (direction == 0) ? sf::Color(360,239,239) : sf::Color(39,39,39);

            for (int deg = 0; deg < 360; deg += deg_span) {
                float base_angle = deg * 3.14159265f / 180.f;

                for (float r = 10.f; r < max_radius; r += radius_span) {
                    float r_next = r + radius_span;

                    float offset = time * sign * 1.8f;
                    float noise1 = (float)noise.noise(r * noiseScale + offset, deg * 0.04f, 5, 0.55f);
                    float noise2 = (float)noise.noise(r_next * noiseScale + offset, deg * 0.04f, 5, 0.55f);

                    float angle1 = base_angle + (noise1 - 0.5f) * amplitude;
                    float angle2 = base_angle + (noise2 - 0.5f) * amplitude;

                    sf::Vertex quad[4] = {
                        {center + sf::Vector2f(r     * cos(angle1 - thickness), r     * sin(angle1 - thickness)), lineColor},
                        {center + sf::Vector2f(r     * cos(angle1 + thickness), r     * sin(angle1 + thickness)), lineColor},
                        {center + sf::Vector2f(r_next* cos(angle2 + thickness), r_next* sin(angle2 + thickness)), lineColor},
                        {center + sf::Vector2f(r_next* cos(angle2 - thickness), r_next* sin(angle2 - thickness)), lineColor}
                    };
                    window.draw(quad, 4, sf::Quads);
                }
            }
        }

        // Viền ngoài
        sf::CircleShape circle(max_radius + radius_span);
        circle.setFillColor(sf::Color::Transparent);
        circle.setOutlineThickness(2);
        circle.setOutlineColor(sf::Color(239, 239, 239));
        circle.setPosition(center - sf::Vector2f(circle.getRadius(), circle.getRadius()));
        window.draw(circle);

        window.display();
    }
    return 0;
}
