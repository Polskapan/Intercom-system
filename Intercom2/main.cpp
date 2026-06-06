#include "Intercom.h"
#include "Apartment.h"
#include "SecurityPost.h"
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <limits>
#include <locale>

// ─── Вспомогательные функции ──────────────────────────────────────────────

static void printSeparator() {
    std::cout << "\n" << std::string(52, '-') << "\n";
}

static void printStatus(const std::vector<std::unique_ptr<Apartment>>& apts,
    const Intercom& intercom) {
    printSeparator();
    std::cout << "  СТАТУС СИСТЕМЫ\n";
    printSeparator();
    std::cout << "  Дверь : " << intercom.getDoor().getStatus() << "\n";
    std::cout << "  Журнал: " << intercom.getLog().getEntries().size() << " записей\n\n";
    for (const auto& apt : apts) {
        std::cout << "  Кв." << apt->getId()
            << "  | блок: " << (apt->isBlocked() ? "ВКЛ " : "выкл")
            << "  | связь: " << (apt->isTalking() ? "ВКЛ " : "выкл")
            << "  | звонит: " << (apt->isRinging() ? "ДА  " : "нет ")
            << "\n";
    }
    printSeparator();
}

static void printMainMenu() {
    std::cout << "\n  ГЛАВНОЕ МЕНЮ\n"
        << "  [1] Посетитель — нажать кнопку квартиры\n"
        << "  [2] Посетитель — открыть ключом\n"
        << "  [3] Квартира   — нажать СВЯЗЬ\n"
        << "  [4] Квартира   — нажать ОТКРЫТЬ\n"
        << "  [5] Квартира   — нажать БЛОКИРОВКА\n"
        << "  [6] Закрыть дверь вручную\n"
        << "  [7] Показать статус системы\n"
        << "  [8] Показать журнал\n"
        << "  [9] Отправить журнал начальнику охраны\n"
        << "  [0] Выход\n"
        << "\n  Выберите действие: ";
}

static int readInt(const std::string& prompt = "") {
    if (!prompt.empty()) std::cout << prompt;
    int v = 0;
    while (!(std::cin >> v)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Введите число: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return v;
}

static int readApartment(const std::vector<std::unique_ptr<Apartment>>& apts) {
    std::cout << "  Номер квартиры (";
    for (size_t i = 0; i < apts.size(); ++i) {
        std::cout << apts[i]->getId();
        if (i + 1 < apts.size()) std::cout << "/";
    }
    std::cout << "): ";
    return readInt();
}

static Apartment* findApt(std::vector<std::unique_ptr<Apartment>>& apts, int id) {
    for (auto& a : apts)
        if (a->getId() == id) return a.get();
    return nullptr;
}

// ─── main ─────────────────────────────────────────────────────────────────

int main() {
    setlocale(LC_ALL, "rus");
    std::cout << "\n╔══════════════════════════════════════╗\n"
        << "║    СИМУЛЯТОР ДОМОФОНА  v1.0          ║\n"
        << "╚══════════════════════════════════════╝\n";

    // --- Инициализация ---
    SecurityPost securityPost("Иванов И.И.");
    Intercom intercom(securityPost);

    std::vector<std::unique_ptr<Apartment>> apartments;
    for (int id : {1, 2, 3, 4}) {
        auto apt = std::make_unique<Apartment>(id);
        apt->setOpenCallback([&intercom](int aptId) {
            intercom.openDoorFromApartment(aptId);
            });
        intercom.subscribe(apt.get(), id);
        intercom.registerApartment(id);
        apartments.push_back(std::move(apt));
    }

    intercom.registerKey("KEY-001", 1);
    intercom.registerKey("KEY-002", 2);
    intercom.registerKey("KEY-003", 3);
    intercom.registerKey("KEY-004", 4);

    std::cout << "\n  Зарегистрированы квартиры: 1, 2, 3, 4\n"
        << "  Ключи: KEY-001 (кв.1)  KEY-002 (кв.2)  KEY-003 (кв.3)  KEY-004 (кв.4)\n";

    // --- Главный цикл ---
    bool running = true;
    while (running) {
        printMainMenu();
        int choice = readInt();

        switch (choice) {

            // ── 1. Посетитель нажимает кнопку ──────────────────────────────
        case 1: {
            int id = readApartment(apartments);
            intercom.visitorPressButton(id);
            break;
        }

              // ── 2. Посетитель открывает ключом ──────────────────────────────
        case 2: {
            std::cout << "  Введите код ключа: ";
            std::string key;
            std::getline(std::cin, key);
            intercom.openWithKey(key);
            break;
        }

              // ── 3. СВЯЗЬ ────────────────────────────────────────────────────
        case 3: {
            int id = readApartment(apartments);
            Apartment* apt = findApt(apartments, id);
            if (apt) apt->pressLink();
            else std::cout << "  Квартира не найдена.\n";
            break;
        }

              // ── 4. ОТКРЫТЬ ──────────────────────────────────────────────────
        case 4: {
            int id = readApartment(apartments);
            Apartment* apt = findApt(apartments, id);
            if (apt) apt->pressOpen();
            else std::cout << "  Квартира не найдена.\n";
            break;
        }

              // ── 5. БЛОКИРОВКА ───────────────────────────────────────────────
        case 5: {
            int id = readApartment(apartments);
            Apartment* apt = findApt(apartments, id);
            if (apt) apt->pressBlock();
            else std::cout << "  Квартира не найдена.\n";
            break;
        }

              // ── 6. Закрыть дверь ────────────────────────────────────────────
        case 6:
            intercom.getDoor().close();
            break;

            // ── 7. Статус ───────────────────────────────────────────────────
        case 7:
            printStatus(apartments, intercom);
            break;

            // ── 8. Журнал ───────────────────────────────────────────────────
        case 8: {
            const auto& entries = intercom.getLog().getEntries();
            printSeparator();
            if (entries.empty()) {
                std::cout << "  Журнал пуст.\n";
            }
            else {
                std::cout << "  ЖУРНАЛ (" << entries.size() << " записей)\n\n";
                for (const auto& e : entries)
                    std::cout << "  " << e->format() << "\n";
            }
            printSeparator();
            break;
        }

              // ── 9. Отправить журнал ─────────────────────────────────────────
        case 9:
            intercom.sendDailyLog();
            std::cout << "\n  --- Содержимое на пульте охраны ---\n";
            securityPost.printLastReceived();
            break;

            // ── 0. Выход ────────────────────────────────────────────────────
        case 0:
            running = false;
            std::cout << "\n  До свидания.\n\n";
            break;

        default:
            std::cout << "  Неверный выбор. Попробуйте снова.\n";
            break;
        }
    }

    return 0;
}
