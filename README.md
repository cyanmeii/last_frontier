# Последний рубеж — консольный Tower Defense на C++17

## Сборка и запуск

```bash
make          # сборка:  g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o build/last_frontier
make run      # собрать и запустить
make clean    # удалить build/
```

Или через CMake: `cmake -S . -B build && cmake --build build`.
На Windows (MinGW/MSYS2) подойдёт та же команда `g++`; в Visual Studio — создать проект и добавить `src/*.cpp`, путь `include` указать в «Дополнительных каталогах включаемых файлов», стандарт — C++17.

Игру можно прогнать скриптом: `printf '1\n\n0\n0\n' | ./build/last_frontier` (команды читаются построчно из stdin).

## Как показать проект преподавателю

1. Откройте терминал в корневой папке проекта и соберите его: `make` (или `cmake -S . -B build && cmake --build build`).
2. Запустите игру командой `make run` либо `./build/last_frontier` и пройдите несколько ходов, вводя команды по запросам программы. Во время показа обратите внимание на выбор цели башней, атаки и появление следующей волны.
3. Чтобы проверить ввод из сценария, выполните `printf '1\n\n0\n0\n' | ./build/last_frontier`. Это пример последовательности строк для stdin; если сценарий не совпадает с текущими запросами игры, запустите программу вручную и вводите команды по очереди.
4. Для проверки пользовательского уровня замените `lf::Game game;` в `src/main.cpp` на пример из раздела «Свой уровень», пересоберите (`make`) и запустите игру. Некорректную строку волны, например `slime:xspd:2dmg`, можно использовать, чтобы показать обработку `WaveParseError`.
5. После демонстрации очистите результат сборки командой `make clean`.

Отдельного набора автоматических тестов в проекте нет: базовая проверка — успешная сборка и запуск игры. Дополнительно можно собрать с санитайзерами и повторить запуск:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -fsanitize=address,undefined -Iinclude src/*.cpp -o build/last_frontier
./build/last_frontier
```

Если папки `build` ещё нет, сначала выполните `make` либо создайте её командой `mkdir -p build` перед сборкой с санитайзерами.

## Структура

```
last_frontier/
├── include/              заголовки: объявления классов
│   ├── Config.hpp        константы (20 клеток дороги, радиус 4, здоровье 3 и 10, ...)
│   ├── Exceptions.hpp    GameException ← WaveParseError, EnemyNotFound
│   ├── Enemy.hpp         Enemy (абстрактный) ← Goblin, Slime, Ent; enum class Element
│   ├── Functors.hpp      InRadius, ByElement, IsDead, CloserToTower, Thicker, Faster
│   ├── WaveGenerator.hpp разбор строк волн → unique_ptr<Enemy>
│   ├── WaveQueue.hpp     очередь волн на std::list
│   ├── Field.hpp         поле: vector<shared_ptr<Enemy>>
│   ├── Tower.hpp         башня: цель, атаки, стратегии наведения
│   ├── Radar.hpp         радар на weak_ptr
│   └── Game.hpp          главный цикл
├── src/                  реализации (.cpp) и main.cpp
├── Makefile, CMakeLists.txt
└── README.md
```

## С чего начать читать

1. `Config.hpp` → `Exceptions.hpp` — самое простое.
2. `Enemy.hpp` / `Enemy.cpp` — иерархия классов, виртуальные функции.
3. `Functors.hpp` — функторы.
4. `WaveGenerator` → `WaveQueue` → `Field` → `Radar` — путь врага по программе.
5. `Tower` → `Game` → `main.cpp`.

## Путь врага и владение

```
строка "slime:2spd:2dmg"
   │  WaveGenerator::generate      создаёт врага
   ▼
unique_ptr<Enemy>   — один владелец (генератор сразу отдаёт и ничего не хранит)
   │  WaveQueue::push (std::move)  волна лежит в std::list
   ▼
Field::accept        unique_ptr → shared_ptr (перемещением, навсегда)
   ▼
shared_ptr<Enemy>   — владельцы: Field (vector) и Tower (текущая цель)
   ▲
Radar хранит weak_ptr — наблюдает, не продлевая жизнь врага
```

## Как игра соответствует ТЗ

| Требование ТЗ                                                                       | Где выполнено                                                                                                                                         |
| ----------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------- |
| Базовый класс врага + три рода; слабости и реакция скорости в производных           | `Enemy.hpp`: `Enemy` с чистыми виртуальными `weakTo`, `onWound`; `Goblin`, `Slime` (скорость ×0.5), `Ent` (×2)                                        |
| Здоровье врага 3, башни 10, дорога 20 клеток, радиус 4                              | `Config.hpp`                                                                                                                                          |
| Врагов по значению в контейнерах нет, только указатели на базу                      | `Field::enemies_`, `WaveQueue::waves_`                                                                                                                |
| Генератор: `unique_ptr`, передача перемещением, не хранит врагов                    | `WaveGenerator::generate`, `WaveQueue::push/pop`, `Field::accept`                                                                                     |
| Поле: `shared_ptr`; башня держит ссылку на цель                                     | `Field`, `Tower::target_`                                                                                                                             |
| Радар: `weak_ptr`, проверка актуальности, «цель потеряна», комментарий «зачем weak» | `Radar.hpp` (комментарий у `struct Track`), `Radar::announceLost`                                                                                     |
| Ручных `new`/`delete` нет                                                           | везде `std::make_unique`. Слово `delete` встречается только в `Enemy(const Enemy&) = delete;` — это запрет копирования, а не оператор удаления памяти |
| Весь текст — `std::string`, символьных массивов нет                                 | везде `std::string`; `const char*` встречается только в сигнатуре `what()` — её диктует `std::exception`                                              |
| Разбор волны методами `find`/`substr`                                               | `WaveGenerator.cpp`                                                                                                                                   |
| Поле — динамический массив, очередь волн — двусвязный список                        | `std::vector` в `Field`, `std::list` в `WaveQueue`                                                                                                    |
| Функторы: «В радиусе», «Стихия», «Ближе к башне», «Толще», «Мертв»                  | `Functors.hpp` (+ «Быстрее» для третьей стратегии)                                                                                                    |
| Выбор цели: `std::sort` с компаратором-функтором, цель — первый элемент             | `Tower::proposeTarget`                                                                                                                                |
| Зонная атака: `std::find_if` + «В радиусе»                                          | `Tower::zoneStrike`                                                                                                                                   |
| Стихийная атака: `std::count_if` + «Стихия»                                         | `Tower::elementStrike` (через `std::ref`, иначе набор ослабленных потеряется в копии функтора)                                                        |
| Зачистка: remove-erase + «Мертв»                                                    | `Field::removeDead`                                                                                                                                   |
| Уровни — конструктор со списком инициализации                                       | `Game(std::initializer_list<std::string>)`                                                                                                            |
| Проверяющий доступ, сообщение «враг номер N не найден — цель потеряна из виду»      | `Field::at` → `EnemyNotFound`, ловится в `Game::chooseTarget`                                                                                         |

Замечания по трактовке ТЗ:

- Очередь волн: волны добавляются в хвост (`push_back`) и выдаются с фронта (`pop_front`), чтобы сохранялся порядок уровня.
- Волна выходит на поле, когда поле пусто либо прошло `kWaveInterval` (6) ходов.
- Ослабление работает только по врагам, уязвимым к этой стихии; повторный удар той же стихией по тому же врагу добивает его.

## Свой уровень

В `main.cpp` вместо `lf::Game game;`:

```cpp
lf::Game game{
    "slime:2spd:2dmg;goblin:4spd:1dmg;ent:1spd:8dmg",   // волна 1
    "goblin:1spd:1dmg"                                   // волна 2
};
```

Ошибка в строке (`slime:xspd:2dmg`, неизвестный род, не хватает полей) даёт исключение `WaveParseError`
с понятным текстом — программа не падает, а печатает «Ошибка: ...».

## Проверка

Сборка без предупреждений с `-Wall -Wextra -Wpedantic`, прогон с `-fsanitize=address,undefined` — без замечаний.
