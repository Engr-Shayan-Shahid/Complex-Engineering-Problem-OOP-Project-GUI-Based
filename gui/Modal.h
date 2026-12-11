#ifndef GUI_MODAL_H
#define GUI_MODAL_H

#include <functional>
#include <stdexcept>
#include "Button.h"
#include "TextField.h"
#include "Easing.h"

class Modal {
private:
    static const int MAX_FIELDS = 6;
    static const int MAX_CHOICES = 4;

    bool active;
    bool closing;
    AnimatedValue appear;
    std::string title;
    std::string errorText;
    float shake;

    int fieldCount;
    std::string labels[MAX_FIELDS];
    TextField fields[MAX_FIELDS];

    int choiceCount;
    std::string choiceNames[MAX_CHOICES];
    int choice;
    AnimatedValue choiceAnim;

    static const int MAX_BINDINGS = 2;
    int bindingCount;
    int dynField[MAX_BINDINGS];
    bool dynRelabel[MAX_BINDINGS];
    std::string dynLabels[MAX_BINDINGS][MAX_CHOICES];
    std::string dynValues[MAX_BINDINGS][MAX_CHOICES];

    Button okButton;
    Button cancelButton;
    std::function<void(const Modal&)> onSubmit;

    sf::Vector2f canvas;
    sf::Vector2f panelPos;
    sf::Vector2f panelSize;

    void layout() {
        float w = 980.0f;
        float h = 300.0f + fieldCount * 128.0f + (choiceCount > 0 ? 120.0f : 0.0f);
        panelSize = {w, h};
        panelPos = {(canvas.x - w) / 2.0f, (canvas.y - h) / 2.0f};
        float y = panelPos.y + 130.0f;
        if (choiceCount > 0) y += 120.0f;
        for (int i = 0; i < fieldCount; ++i) {
            fields[i].setRect({panelPos.x + 60.0f, y + 44.0f}, {w - 120.0f, 72.0f});
            y += 128.0f;
        }
        okButton.setRect({panelPos.x + w - 60.0f - 290.0f, panelPos.y + h - 118.0f}, {290.0f, 78.0f});
        cancelButton.setRect({panelPos.x + w - 60.0f - 290.0f - 24.0f - 230.0f, panelPos.y + h - 118.0f}, {230.0f, 78.0f});
    }

    sf::FloatRect choiceRect(int i) const {
        float totalW = panelSize.x - 120.0f;
        float cw = totalW / choiceCount;
        return sf::FloatRect({panelPos.x + 60.0f + cw * i, panelPos.y + 130.0f}, {cw, 76.0f});
    }

    void applyChoice() {
        for (int b = 0; b < bindingCount; ++b) {
            int f = dynField[b];
            if (f < 0 || f >= fieldCount) continue;
            if (dynRelabel[b]) labels[f] = dynLabels[b][choice];
            fields[f].setText(dynValues[b][choice]);
        }
    }

    void focusNext(int dir) {
        int cur = -1;
        for (int i = 0; i < fieldCount; ++i) {
            if (fields[i].hasFocus()) cur = i;
        }
        for (int i = 0; i < fieldCount; ++i) fields[i].setFocus(false);
        if (fieldCount == 0) return;
        int n = cur < 0 ? (dir > 0 ? 0 : fieldCount - 1) : (cur + dir + fieldCount) % fieldCount;
        fields[n].setFocus(true);
    }

    void submit() {
        try {
            if (onSubmit) onSubmit(*this);
            closing = true;
            appear.set(0.0f);
            errorText.clear();
        } catch (const std::exception& e) {
            errorText = e.what();
            shake = 0.0f;
        }
    }

public:
    Modal()
        : active(false), closing(false), appear(0.0f, 14.0f), shake(1.0f), fieldCount(0), choiceCount(0), choice(0),
          choiceAnim(0.0f, 16.0f), bindingCount(0), okButton("Confirm", ButtonStyle::Primary, 30),
          cancelButton("Cancel", ButtonStyle::Ghost, 30), canvas(2560, 1440), panelSize(980, 600) {
    }

    void setCanvas(sf::Vector2f c) { canvas = c; }
    bool isOpen() const { return active; }

    void open(const std::string& heading, const std::string& confirmLabel) {
        title = heading;
        okButton.setLabel(confirmLabel);
        errorText.clear();
        fieldCount = 0;
        choiceCount = 0;
        choice = 0;
        choiceAnim.snap(0.0f);
        bindingCount = 0;
        onSubmit = nullptr;
        active = true;
        closing = false;
        appear.snap(0.0f);
        appear.set(1.0f);
    }

    void addField(const std::string& label, const std::string& value, bool numeric) {
        if (fieldCount >= MAX_FIELDS) return;
        labels[fieldCount] = label;
        fields[fieldCount].configure(value, "", numeric, 40);
        ++fieldCount;
    }

    void setChoices(int count, const std::string* names) {
        choiceCount = count > MAX_CHOICES ? MAX_CHOICES : count;
        for (int i = 0; i < choiceCount; ++i) choiceNames[i] = names[i];
        choice = 0;
        choiceAnim.snap(0.0f);
    }

    void bindChoiceToField(int fieldIndex, const std::string* newLabels, const std::string* newValues) {
        if (bindingCount >= MAX_BINDINGS) return;
        int b = bindingCount++;
        dynField[b] = fieldIndex;
        dynRelabel[b] = newLabels != nullptr;
        for (int i = 0; i < choiceCount; ++i) {
            dynLabels[b][i] = newLabels != nullptr ? newLabels[i] : "";
            dynValues[b][i] = newValues[i];
        }
        applyChoice();
    }

    void begin(std::function<void(const Modal&)> handler) {
        onSubmit = handler;
        layout();
        if (fieldCount > 0) fields[0].setFocus(true);
    }

    const std::string& value(int i) const { return fields[i].getText(); }
    int selectedChoice() const { return choice; }

    void update(float dt, const Pointer& ptr) {
        if (!active) return;
        appear.update(dt);
        if (closing && appear.get() < 0.02f) {
            active = false;
            closing = false;
            return;
        }
        choiceAnim.set(static_cast<float>(choice));
        choiceAnim.update(dt);
        for (int i = 0; i < fieldCount; ++i) fields[i].update(dt);
        okButton.update(dt, ptr);
        cancelButton.update(dt, ptr);
        if (shake < 1.0f) shake += dt * 2.5f;
    }

    void handle(const Input& in) {
        if (!active || closing) return;
        if (in.keyEscape) {
            closing = true;
            appear.set(0.0f);
            return;
        }
        if (in.keyTab) focusNext(in.keyShift ? -1 : 1);
        if (in.keyEnter) {
            submit();
            return;
        }

        if (in.leftPressed && choiceCount > 0) {
            for (int i = 0; i < choiceCount; ++i) {
                sf::FloatRect r = choiceRect(i);
                if (Draw::inside(in.mouse, r.position, r.size) && choice != i) {
                    choice = i;
                    applyChoice();
                }
            }
        }

        for (int i = 0; i < fieldCount; ++i) {
            fields[i].handleClick(in);
            fields[i].handleKeys(in);
        }

        if (cancelButton.handle(in)) {
            closing = true;
            appear.set(0.0f);
        }
        if (okButton.handle(in)) submit();
    }

    void draw(sf::RenderTarget& t, const Palette& pal, const FontBank& fonts) const {
        if (!active) return;
        float a = Easing::clamp01(appear.get());
        float saved = Draw::alphaScale();

        sf::Color dim = pal.bg;
        dim.a = static_cast<std::uint8_t>(190 * a);
        Draw::alphaScale() = 1.0f;
        Draw::rect(t, {0, 0}, canvas, dim);

        float lift = (1.0f - Easing::outCubic(a)) * 70.0f;
        float sx = shake < 1.0f ? std::sin(shake * 40.0f) * 14.0f * (1.0f - shake) : 0.0f;

        sf::View saveView = t.getView();
        sf::View moved = saveView;
        moved.move({-sx, -lift});
        t.setView(moved);

        Draw::alphaScale() = a;
        Draw::shadow(t, panelPos, panelSize, 36.0f, pal.shadow, 1.5f);
        Draw::rounded(t, panelPos, panelSize, 36.0f, pal.panel, pal.line, 2.0f);
        Draw::rounded(t, panelPos, {panelSize.x, 14.0f}, 7.0f, pal.accent);
        Draw::text(t, fonts.bold(), title, 46, {panelPos.x + 60.0f, panelPos.y + 80.0f}, pal.text);

        if (choiceCount > 0) {
            sf::FloatRect first = choiceRect(0);
            Draw::rounded(t, first.position, {panelSize.x - 120.0f, first.size.y}, 22.0f, pal.panelAlt);
            float hx = first.position.x + choiceAnim.get() * first.size.x;
            Draw::rounded(t, {hx + 6.0f, first.position.y + 6.0f}, {first.size.x - 12.0f, first.size.y - 12.0f}, 17.0f,
                          pal.accent);
            for (int i = 0; i < choiceCount; ++i) {
                sf::FloatRect r = choiceRect(i);
                Draw::text(t, fonts.bold(), choiceNames[i], 28,
                           {r.position.x + r.size.x / 2.0f, r.position.y + r.size.y / 2.0f},
                           i == choice ? pal.onAccent : pal.textDim, Align::Center);
            }
        }

        for (int i = 0; i < fieldCount; ++i) {
            Draw::text(t, fonts.regular(), labels[i], 26, fieldLabelPos(i), pal.textDim);
            fields[i].draw(t, pal, fonts);
        }
        if (!errorText.empty()) {
            Draw::text(t, fonts.bold(), errorText, 26, {panelPos.x + 60.0f, panelPos.y + panelSize.y - 148.0f}, pal.bad,
                       Align::Left, panelSize.x - 120.0f);
        }
        cancelButton.draw(t, pal, fonts);
        okButton.draw(t, pal, fonts);

        t.setView(saveView);
        Draw::alphaScale() = saved;
    }
private:
    sf::Vector2f fieldLabelPos(int i) const {
        float y = panelPos.y + 130.0f + (choiceCount > 0 ? 120.0f : 0.0f) + i * 128.0f;
        return {panelPos.x + 64.0f, y + 16.0f};
    }
};

#endif
