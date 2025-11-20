#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
using namespace sf;

void openCells(int x, int y, int gridLogic[12][12], int gridView[12][12]) {
    if (x < 1 || x > 10 || y < 1 || y > 10) return;
    if (gridView[x][y] != 10) return;
    gridView[x][y] = gridLogic[x][y];

    if (gridLogic[x][y] == 0) {
        openCells(x + 1, y, gridLogic, gridView);
        openCells(x - 1, y, gridLogic, gridView);
        openCells(x, y + 1, gridLogic, gridView);
        openCells(x, y - 1, gridLogic, gridView);
        openCells(x + 1, y + 1, gridLogic, gridView);
        openCells(x - 1, y - 1, gridLogic, gridView);
        openCells(x + 1, y - 1, gridLogic, gridView);
        openCells(x - 1, y + 1, gridLogic, gridView);
    }
}

void doubleClickOpen(int x, int y, int gridLogic[12][12], int gridView[12][12]) {
    int flagCount = 0;
    if (gridLogic[x][y] == 0) {
        openCells(x, y, gridLogic, gridView);
    }
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 1 && nx <= 10 && ny >= 1 && ny <= 10 && gridView[nx][ny] == 11) {
                flagCount++;
            }
        }
    }

    if (flagCount == gridLogic[x][y]) {
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 1 && nx <= 10 && ny >= 1 && ny <= 10 && gridView[nx][ny] == 10 && gridLogic[nx][ny] != 9) {
                    gridView[nx][ny] = gridLogic[nx][ny];
                    if (gridLogic[nx][ny] == 0) {
                        openCells(nx, ny, gridLogic, gridView);
                    }
                }
            }
        }
    }
}

bool checkWin(int gridLogic[12][12], int gridView[12][12]) {
    for (int i = 1; i <= 10; i++) {
        for (int j = 1; j <= 10; j++) {
            if (gridLogic[i][j] != 9 && gridView[i][j] == 10) {
                return false;
            }
        }
    }
    return true;
}

void lose() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Game Over", sf::Style::Default);
    window.setFramerateLimit(60);

    // Структура для частиц мины
    struct Particle {
        sf::Vector2f position;
        sf::Vector2f velocity;
        sf::Color color;
        float size;
        float lifetime;
    };
    std::vector<Particle> particles;

    // Структура для клеток сетки
    struct GridCell {
        sf::Vector2f position;
        sf::Vector2f targetPosition;
        sf::Vector2f velocity;
        float rotation;
        float rotationSpeed;
        float size;
        float lifetime;
    };
    std::vector<GridCell> cells;

    // Создаем сетку 20x15
    const int gridWidth = 20;
    const int gridHeight = 15;
    const float cellSize = 40.0f;

    for (int x = 0; x < gridWidth; x++) {
        for (int y = 0; y < gridHeight; y++) {
            GridCell cell;
            cell.position = sf::Vector2f(
                (window.getSize().x - gridWidth * cellSize) / 2 + x * cellSize,
                (window.getSize().y - gridHeight * cellSize) / 2 + y * cellSize
            );
            cell.targetPosition = cell.position;
            cell.velocity = sf::Vector2f(0, 0);
            cell.rotation = 0;
            cell.rotationSpeed = (rand() % 100 - 50) / 10.0f;
            cell.size = cellSize;
            cell.lifetime = 1.0f;
            cells.push_back(cell);
        }
    }

    // Взрыв в центре экрана
    const int explosionParticles = 500;
    for (int i = 0; i < explosionParticles; i++) {
        float angle = (rand() % 360) * 3.14159f / 180.0f;
        float speed = 5.0f + (rand() % 15);
        float size = 2.0f + (rand() % 8);

        particles.push_back({
            sf::Vector2f(400, 300), // Центр экрана
            sf::Vector2f(cos(angle) * speed, sin(angle) * speed),
            (rand() % 2 == 0) ?
                sf::Color(255, 100 + rand() % 100, 0) : // Оранжевый
                sf::Color(200 + rand() % 55, 50, 50),   // Красный
            size,
            1.5f + (rand() % 100) * 0.01f
            });
    }

    sf::Clock clock;
    sf::Font font;
    sf::Text gameOverText;

    if (font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        gameOverText.setFont(font);
        gameOverText.setString("BOOM! GAME OVER");
        gameOverText.setCharacterSize(60);
        gameOverText.setFillColor(sf::Color(255, 50, 50));
        gameOverText.setOutlineColor(sf::Color::Black);
        gameOverText.setOutlineThickness(2);
        gameOverText.setPosition(
            400 - gameOverText.getLocalBounds().width / 2,
            50
        );
    }

    // Главный цикл анимации
    bool explosionTriggered = false;
    float explosionTime = 0.0f;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed ||
                (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
                window.close();
            }
        }

        float dt = clock.restart().asSeconds();
        explosionTime += dt;

        // Запускаем эффект распада сетки через 0.3 секунды
        if (explosionTime > 0.3f && !explosionTriggered) {
            explosionTriggered = true;

            // Задаем случайные цели для клеток сетки
            for (auto& cell : cells) {
                cell.targetPosition = cell.position + sf::Vector2f(
                    (rand() % 200 - 100) * 5.0f,
                    (rand() % 200 - 100) * 5.0f
                );
                cell.velocity = (cell.targetPosition - cell.position) * 0.1f;
                cell.lifetime = 2.0f + (rand() % 100) * 0.01f;
            }
        }

        // Обновляем клетки сетки
        for (auto& cell : cells) {
            cell.position += cell.velocity;
            cell.rotation += cell.rotationSpeed * dt * 10.0f;
            cell.lifetime -= dt * 0.5f;
            cell.velocity *= 0.95f; // Замедление
        }

        // Обновляем частицы взрыва
        for (auto& p : particles) {
            p.position += p.velocity;
            p.velocity *= 0.97f; // Сопротивление воздуха
            p.velocity.y += 0.1f; // Гравитация
            p.lifetime -= dt;
            p.size *= 0.99f; // Уменьшение размера
        }

        // Удаляем старые частицы
        particles.erase(
            std::remove_if(particles.begin(), particles.end(),
                [](const Particle& p) { return p.lifetime <= 0 || p.size < 0.1f; }),
            particles.end()
        );

        // Добавляем новые частицы дыма
        if (explosionTriggered && rand() % 3 == 0) {
            particles.push_back({
                sf::Vector2f(400 + (rand() % 100 - 50), 300 + (rand() % 100 - 50)),
                sf::Vector2f((rand() % 100 - 50) / 10.0f, -2.0f - (rand() % 10) / 5.0f),
                sf::Color(100 + rand() % 50, 100 + rand() % 50, 100 + rand() % 50),
                10.0f + (rand() % 20),
                3.0f + (rand() % 100) * 0.01f
                });
        }

        // Рисуем
        window.clear(sf::Color(20, 20, 30)); // Темно-синий фон

        // Рисуем клетки сетки
        for (const auto& cell : cells) {
            if (cell.lifetime > 0) {
                sf::RectangleShape rect(sf::Vector2f(cell.size, cell.size));
                rect.setPosition(cell.position);
                rect.setOrigin(cell.size / 2, cell.size / 2);
                rect.setRotation(cell.rotation);

                // Прозрачность зависит от времени жизни
                sf::Color cellColor(150, 150, 180, static_cast<sf::Uint8>(cell.lifetime * 150));
                rect.setFillColor(cellColor);
                rect.setOutlineThickness(1);
                rect.setOutlineColor(sf::Color(100, 100, 130, static_cast<sf::Uint8>(cell.lifetime * 200)));

                window.draw(rect);
            }
        }

        // Рисуем частицы
        for (const auto& p : particles) {
            if (p.lifetime > 0) {
                sf::CircleShape circle(p.size);
                circle.setOrigin(p.size, p.size);
                circle.setPosition(p.position);
                circle.setFillColor(sf::Color(
                    p.color.r,
                    p.color.g,
                    p.color.b,
                    static_cast<sf::Uint8>(p.lifetime * 255)
                ));
                window.draw(circle);
            }
        }

        // Рисуем текст
        if (gameOverText.getString().getSize() > 0) {
            // Пульсирующий эффект
            float scale = 1.0f + sin(explosionTime * 3.0f) * 0.05f;
            gameOverText.setScale(scale, scale);

            // Дрожание
            gameOverText.setPosition(
                400 - gameOverText.getLocalBounds().width / 2 + sin(explosionTime * 10) * 3,
                50 + cos(explosionTime * 8) * 2
            );

            // Мигание
            gameOverText.setFillColor(sf::Color(
                255,
                50 + sin(explosionTime * 5) * 50,
                50,
                static_cast<sf::Uint8>(200 + sin(explosionTime * 3) * 55)
            ));

            window.draw(gameOverText);
        }

        // Инструкция для выхода
        sf::Text exitText;
        if (font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
            exitText.setFont(font);
            exitText.setString("Press ESC to exit");
            exitText.setCharacterSize(24);
            exitText.setFillColor(sf::Color(200, 200, 200, 150));
            exitText.setPosition(
                window.getSize().x - exitText.getLocalBounds().width - 20,
                window.getSize().y - 40
            );
            window.draw(exitText);
        }

        window.display();
    }
}

void WIN() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Victory!", sf::Style::Default);
    window.setFramerateLimit(60);

    struct Particle {
        sf::Vector2f position;
        sf::Vector2f velocity;
        sf::Color color;
        float lifetime;
    };

    std::vector<Particle> particles;
    sf::Clock clock;
    sf::Font font;
    sf::Text winText;

    // Попробуем загрузить шрифт (опционально)
    if (font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        winText.setFont(font);
        winText.setString("YOU WIN!");
        winText.setCharacterSize(80);
        winText.setFillColor(sf::Color::White);
        winText.setPosition(
            400 - winText.getLocalBounds().width / 2,
            300 - winText.getLocalBounds().height / 2
        );
    }

    // Создаем начальный взрыв
    for (int i = 0; i < 500; i++) {
        float angle = (rand() % 360) * 3.14159f / 180.0f;
        float speed = 2.0f + (rand() % 5);
        particles.push_back({
            sf::Vector2f(400, 300), // Центр экрана
            sf::Vector2f(cos(angle) * speed, sin(angle) * speed),
            sf::Color(rand() % 256, rand() % 256, rand() % 256),
            2.0f + (rand() % 100) * 0.01f
            });
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed ||
                (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
                window.close();
            }
        }

        // Обновление частиц
        float dt = clock.restart().asSeconds();
        for (auto& p : particles) {
            p.position += p.velocity;
            p.velocity.y += 0.1f; // Гравитация
            p.lifetime -= dt;
        }

        // Удаление "мертвых" частиц
        particles.erase(
            std::remove_if(particles.begin(), particles.end(),
                [](const Particle& p) { return p.lifetime <= 0; }),
            particles.end()
        );

        // Добавление новых частиц
        if (particles.size() < 300 && rand() % 5 == 0) {
            float angle = (rand() % 360) * 3.14159f / 180.0f;
            float speed = 1.0f + (rand() % 3);
            particles.push_back({
                sf::Vector2f(400, 300),
                sf::Vector2f(cos(angle) * speed, sin(angle) * speed),
                sf::Color(rand() % 256, rand() % 256, rand() % 256),
                1.5f + (rand() % 50) * 0.01f
                });
        }

        // Отрисовка
        window.clear(sf::Color::Black);

        // Рисуем частицы
        sf::VertexArray pointCloud(sf::Points);
        for (const auto& p : particles) {
            float alpha = std::min(255.0f, p.lifetime * 200);
            sf::Color renderColor = p.color;
            renderColor.a = static_cast<sf::Uint8>(alpha);
            pointCloud.append(sf::Vertex(p.position, renderColor));
        }
        window.draw(pointCloud);

        // Рисуем текст победы
        if (winText.getString().getSize() > 0) {
            winText.setFillColor(sf::Color(255, 255, 255,
                static_cast<sf::Uint8>(128 + 127 * sin(clock.getElapsedTime().asSeconds() * 2))
            ));
            window.draw(winText);
        }

        window.display();
    }
}

int main() {
    RenderWindow app(VideoMode(400, 400), "Minesweeper!");
    srand(time(0));
    int w = 32;
    int gridLogic[12][12];
    int gridView[12][12];
    Texture t;
    t.loadFromFile("C:\\Users\\ASUS\\Desktop\\Дитя С++\\saper.jpg");
    Sprite s(t);
    int numberofclick = 0;
    bool first_click = false;
    bool double_click = false;
    Clock clock;

    for (int i = 1; i <= 10; i++)
        for (int j = 1; j <= 10; j++) {
            gridView[i][j] = 10;
            if (i == 5 && j == 5) continue;
            if (rand() % 5 == 0) gridLogic[i][j] = 9;
            else gridLogic[i][j] = 0;
        }

    for (int i = 1; i <= 10; i++)
        for (int j = 1; j <= 10; j++) {
            int n = 0;
            if (gridLogic[i][j] == 9) continue;
            if (i + 1 <= 10 && gridLogic[i + 1][j] == 9) n++;
            if (j + 1 <= 10 && gridLogic[i][j + 1] == 9) n++;
            if (i - 1 >= 1 && gridLogic[i - 1][j] == 9) n++;
            if (j - 1 >= 1 && gridLogic[i][j - 1] == 9) n++;
            if (i + 1 <= 10 && j + 1 <= 10 && gridLogic[i + 1][j + 1] == 9) n++;
            if (i - 1 >= 1 && j - 1 >= 1 && gridLogic[i - 1][j - 1] == 9) n++;
            if (i - 1 >= 1 && j + 1 <= 10 && gridLogic[i - 1][j + 1] == 9) n++;
            if (i + 1 <= 10 && j - 1 >= 1 && gridLogic[i + 1][j - 1] == 9) n++;
            gridLogic[i][j] = n;
        }

    while (app.isOpen()) {
        Event e;
        Vector2i pos = Mouse::getPosition(app);
        int x = pos.x / w;
        int y = pos.y / w;

        while (app.pollEvent(e)) {
            if (e.type == Event::Closed)
                app.close();

            if (e.type == Event::MouseButtonPressed) {
                if (first_click == false) {
                    for (int dx = -1; dx <= 1; dx++) {
                        for (int dy = -1; dy <= 1; dy++) {
                            int nx = x + dx;
                            int ny = y + dy;
                            if (nx >= 1 && nx <= 10 && ny >= 1 && ny <= 10 && gridLogic[nx][ny] != 9) {
                                gridView[nx][ny] = gridLogic[nx][ny];
                                if (gridLogic[nx][ny] == 0) {
                                    openCells(nx, ny, gridLogic, gridView);
                                }
                            }
                        }
                    }
                    first_click = true;
                }
                if (e.mouseButton.button == Mouse::Left) {
                    if (clock.getElapsedTime().asMilliseconds() < 300) {
                        double_click = true;
                    }
                    else {
                        double_click = false;
                    }
                    clock.restart();

                    if (double_click) {
                        if (gridView[x][y] > 0 && gridView[x][y] < 9) {
                            doubleClickOpen(x, y, gridLogic, gridView);
                        }
                    }
                    else {
                        openCells(x, y, gridLogic, gridView);
                        if (gridView[x][y] == 9) { app.close(); lose(); }
                    }
                }
                else if (e.mouseButton.button == Mouse::Right) {
                    if (gridView[x][y] == 10) gridView[x][y] = 11;
                    else if (gridView[x][y] == 11) gridView[x][y] = 10;
                }

                if (checkWin(gridLogic, gridView)) {
                    app.close();
                    WIN();
                }
            }
        }
        app.clear(Color::White);
        for (int i = 1; i <= 10; i++)
            for (int j = 1; j <= 10; j++) {
                s.setTextureRect(IntRect(gridView[i][j] * w, 0, w, w));
                s.setPosition(i * w, j * w);
                app.draw(s);
            }

        app.display();
    }

    return 0;
}