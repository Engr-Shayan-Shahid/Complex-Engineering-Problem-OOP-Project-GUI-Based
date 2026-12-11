#ifndef GUI_DRAW_H
#define GUI_DRAW_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include <string>

enum class Align { Left, Center, Right };

class Draw {
public:
    static float& alphaScale() {
        static float a = 1.0f;
        return a;
    }

    static sf::Color tint(const sf::Color& c) {
        return sf::Color(c.r, c.g, c.b, static_cast<std::uint8_t>(c.a * alphaScale()));
    }

    static sf::Color fade(const sf::Color& c, float f) {
        return sf::Color(c.r, c.g, c.b, static_cast<std::uint8_t>(c.a * f));
    }

    static bool inside(sf::Vector2f p, sf::Vector2f pos, sf::Vector2f size) {
        return p.x >= pos.x && p.x <= pos.x + size.x && p.y >= pos.y && p.y <= pos.y + size.y;
    }

    static void rect(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size, const sf::Color& c) {
        sf::RectangleShape r(size);
        r.setPosition(pos);
        r.setFillColor(tint(c));
        t.draw(r);
    }

    static void rounded(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size, float radius,
                        const sf::Color& fill, const sf::Color& outline = sf::Color::Transparent,
                        float outlineWidth = 0.0f) {
        float maxR = std::fmin(size.x, size.y) / 2.0f;
        if (radius > maxR) radius = maxR;
        const int seg = 10;
        sf::ConvexShape s;
        s.setPointCount(static_cast<std::size_t>(seg + 1) * 4);
        const float pi = 3.14159265f;
        sf::Vector2f centers[4] = {
            {pos.x + size.x - radius, pos.y + radius},
            {pos.x + size.x - radius, pos.y + size.y - radius},
            {pos.x + radius, pos.y + size.y - radius},
            {pos.x + radius, pos.y + radius}
        };
        std::size_t idx = 0;
        for (int c = 0; c < 4; ++c) {
            for (int i = 0; i <= seg; ++i) {
                float a = (-90.0f + c * 90.0f + 90.0f * i / seg) * pi / 180.0f;
                s.setPoint(idx++, {centers[c].x + std::cos(a) * radius, centers[c].y + std::sin(a) * radius});
            }
        }
        s.setFillColor(tint(fill));
        if (outlineWidth > 0.0f) {
            s.setOutlineColor(tint(outline));
            s.setOutlineThickness(-outlineWidth);
        }
        t.draw(s);
    }

    static void shadow(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size, float radius,
                       const sf::Color& color, float strength = 1.0f) {
        for (int i = 0; i < 5; ++i) {
            float grow = 4.0f + i * 7.0f;
            sf::Color c = color;
            c.a = static_cast<std::uint8_t>(26.0f * strength / (1.0f + i * 0.55f));
            rounded(t, {pos.x - grow, pos.y - grow + 14.0f}, {size.x + grow * 2.0f, size.y + grow * 2.0f},
                    radius + grow, c);
        }
    }

    static void circle(sf::RenderTarget& t, sf::Vector2f center, float r, const sf::Color& fill,
                       const sf::Color& outline = sf::Color::Transparent, float outlineWidth = 0.0f) {
        sf::CircleShape c(r, 64);
        c.setOrigin({r, r});
        c.setPosition(center);
        c.setFillColor(tint(fill));
        if (outlineWidth > 0.0f) {
            c.setOutlineColor(tint(outline));
            c.setOutlineThickness(-outlineWidth);
        }
        t.draw(c);
    }

    static void radial(sf::RenderTarget& t, sf::Vector2f center, float r, const sf::Color& color) {
        const int segs = 48;
        const float pi = 3.14159265f;
        sf::Color mid = tint(color);
        mid.a = static_cast<std::uint8_t>(mid.a * 0.38f);
        sf::Color edge = tint(color);
        edge.a = 0;
        sf::Color core = tint(color);

        sf::VertexArray fan(sf::PrimitiveType::TriangleFan, static_cast<std::size_t>(segs) + 2);
        fan[0] = sf::Vertex{center, core};
        for (int i = 0; i <= segs; ++i) {
            float a = 2.0f * pi * i / segs;
            fan[static_cast<std::size_t>(i) + 1] = sf::Vertex{{center.x + std::cos(a) * r * 0.5f, center.y + std::sin(a) * r * 0.5f}, mid};
        }
        t.draw(fan);

        sf::VertexArray strip(sf::PrimitiveType::TriangleStrip, static_cast<std::size_t>(segs + 1) * 2);
        for (int i = 0; i <= segs; ++i) {
            float a = 2.0f * pi * i / segs;
            float ca = std::cos(a);
            float sa = std::sin(a);
            strip[static_cast<std::size_t>(i) * 2] = sf::Vertex{{center.x + ca * r * 0.5f, center.y + sa * r * 0.5f}, mid};
            strip[static_cast<std::size_t>(i) * 2 + 1] = sf::Vertex{{center.x + ca * r, center.y + sa * r}, edge};
        }
        t.draw(strip);
    }

    static void glow(sf::RenderTarget& t, sf::Vector2f center, float r, const sf::Color& color, float strength) {
        float a = color.a * strength;
        if (a > 255.0f) a = 255.0f;
        if (a < 1.0f) return;
        sf::Color c = color;
        c.a = static_cast<std::uint8_t>(a);
        radial(t, center, r, c);
    }

    static void line(sf::RenderTarget& t, sf::Vector2f a, sf::Vector2f b, float width, const sf::Color& c) {
        sf::Vector2f d = b - a;
        float len = std::sqrt(d.x * d.x + d.y * d.y);
        if (len < 0.001f) return;
        sf::Vector2f n(-d.y / len * width / 2.0f, d.x / len * width / 2.0f);
        sf::Color col = tint(c);
        sf::VertexArray va(sf::PrimitiveType::TriangleStrip, 4);
        va[0] = sf::Vertex{a + n, col};
        va[1] = sf::Vertex{a - n, col};
        va[2] = sf::Vertex{b + n, col};
        va[3] = sf::Vertex{b - n, col};
        t.draw(va);
    }

    static void ring(sf::RenderTarget& t, sf::Vector2f center, float inner, float outer, float startDeg,
                     float sweepDeg, const sf::Color& c) {
        if (std::fabs(sweepDeg) < 0.05f) return;
        int segs = static_cast<int>(std::fabs(sweepDeg) / 3.0f) + 2;
        sf::Color col = tint(c);
        sf::VertexArray va(sf::PrimitiveType::TriangleStrip, static_cast<std::size_t>(segs + 1) * 2);
        const float pi = 3.14159265f;
        for (int i = 0; i <= segs; ++i) {
            float a = (startDeg + sweepDeg * i / segs) * pi / 180.0f;
            float ca = std::cos(a);
            float sa = std::sin(a);
            va[static_cast<std::size_t>(i) * 2] = sf::Vertex{{center.x + ca * outer, center.y + sa * outer}, col};
            va[static_cast<std::size_t>(i) * 2 + 1] = sf::Vertex{{center.x + ca * inner, center.y + sa * inner}, col};
        }
        t.draw(va);
    }

    static void gradientV(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size, const sf::Color& top,
                          const sf::Color& bottom) {
        sf::VertexArray va(sf::PrimitiveType::TriangleStrip, 4);
        va[0] = sf::Vertex{pos, tint(top)};
        va[1] = sf::Vertex{{pos.x + size.x, pos.y}, tint(top)};
        va[2] = sf::Vertex{{pos.x, pos.y + size.y}, tint(bottom)};
        va[3] = sf::Vertex{{pos.x + size.x, pos.y + size.y}, tint(bottom)};
        t.draw(va);
    }

    static void gradientH(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size, const sf::Color& left,
                          const sf::Color& right) {
        sf::VertexArray va(sf::PrimitiveType::TriangleStrip, 4);
        va[0] = sf::Vertex{pos, tint(left)};
        va[1] = sf::Vertex{{pos.x + size.x, pos.y}, tint(right)};
        va[2] = sf::Vertex{{pos.x, pos.y + size.y}, tint(left)};
        va[3] = sf::Vertex{{pos.x + size.x, pos.y + size.y}, tint(right)};
        t.draw(va);
    }

    static sf::String toSf(const std::string& s) {
        return sf::String::fromUtf8(s.begin(), s.end());
    }

    static float measure(const sf::Font& font, const std::string& s, unsigned size) {
        sf::Text text(font, toSf(s), size);
        return text.getLocalBounds().size.x;
    }

    static std::string fit(const sf::Font& font, const std::string& s, unsigned size, float maxWidth) {
        if (maxWidth <= 0.0f || measure(font, s, size) <= maxWidth) return s;
        std::string cut = s;
        while (!cut.empty() && measure(font, cut + "...", size) > maxWidth) {
            cut.pop_back();
        }
        return cut + "...";
    }

    static void textFit(sf::RenderTarget& t, const sf::Font& font, const std::string& s, unsigned maxSize,
                        sf::Vector2f anchor, const sf::Color& c, Align align, float maxWidth) {
        unsigned size = maxSize;
        while (size > maxSize * 6 / 10 && measure(font, s, size) > maxWidth) {
            size -= 2;
        }
        text(t, font, s, size, anchor, c, align, maxWidth);
    }

    static void text(sf::RenderTarget& t, const sf::Font& font, const std::string& s, unsigned size,
                     sf::Vector2f anchor, const sf::Color& c, Align align = Align::Left, float maxWidth = 0.0f) {
        std::string shown = fit(font, s, size, maxWidth);
        sf::Text text(font, toSf(shown), size);
        sf::FloatRect b = text.getLocalBounds();
        float ox = 0.0f;
        if (align == Align::Center) ox = b.position.x + b.size.x / 2.0f;
        if (align == Align::Right) ox = b.position.x + b.size.x;
        text.setOrigin({ox, font.getLineSpacing(size) / 2.0f});
        text.setPosition(anchor);
        text.setFillColor(tint(c));
        t.draw(text);
    }
};

#endif
