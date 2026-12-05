# Лабораторная работа №2. Система управления музеем

Объектная модель музея на C++17: коллекция, выставки, билеты и экскурсии, реставрация,
исследования, финансы, безопасность и услуги для посетителей.

## Сборка, запуск и тесты

```bash
cmake -S . -B build
cmake --build build
./build/museum
ctest --test-dir build --output-on-failure
```

С генератором Visual Studio программа находится в `build\Debug\museum.exe`, а для `ctest` нужен ключ `-C Debug`.

Список команд консоли выводит `help`, выход — `exit` или `quit`.

## Классы

Формат строки: `Класс | число полей | число методов | связанные классы`.

Поля — собственные поля класса без унаследованных. Методы — без конструкторов, деструкторов и простых геттеров.
Связанные классы — те, что входят в класс как поле или параметр метода (для связей по ID — параметр метода).

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| AccessCard | 4 | 3 | — |
| AccessLog | 4 | 2 | — |
| Address | 4 | 3 | — |
| AlarmSystem | 3 | 4 | — |
| Artifact | 4 | 3 | — (наследник Exhibit) |
| AudioGuide | 4 | 4 | Visitor |
| Book | 4 | 2 | — |
| Budget | 3 | 4 | — |
| Cafe | 4 | 4 | ShopItem |
| ClimateLog | 3 | 4 | — |
| ConditionReport | 4 | 3 | Exhibit |
| Curator | 2 | 3 | — (наследник Employee) |
| Department | 5 | 7 | Curator, Exhibit |
| Donation | 4 | 3 | Budget |
| Employee | 3 | 4 | — (наследник Person) |
| Event | 6 | 3 | — |
| Exhibit | 5 | 5 | — |
| Exhibition | 6 | 6 | Exhibit |
| Expense | 5 | 4 | Budget |
| FeedbackBoard | 2 | 5 | VisitorFeedback |
| Fossil | 3 | 3 | — (наследник Artifact) |
| Grant | 4 | 4 | Budget |
| Guide | 2 | 5 | — (наследник Employee) |
| Incident | 5 | 3 | — |
| InsurancePolicy | 4 | 4 | Exhibit |
| Invoice | 5 | 3 | — |
| Jewelry | 3 | 3 | — (наследник Artifact) |
| Library | 2 | 5 | Book |
| LoanAgreement | 5 | 4 | Exhibit |
| Manuscript | 3 | 3 | — (наследник Artifact) |
| Membership | 3 | 4 | Visitor |
| Museum | 7 | 14 | Address, Budget, Department, Employee, Exhibit, Exhibition |
| MuseumShop | 2 | 4 | ShopItem |
| Painting | 4 | 3 | — (наследник Artifact) |
| ParkingLot | 3 | 4 | — |
| Person | 3 | 3 | — |
| Publication | 4 | 4 | Researcher |
| ResearchProject | 6 | 7 | Publication, Researcher |
| Researcher | 2 | 4 | — (наследник Employee) |
| RestorationLab | 3 | 7 | RestorationMaterial, RestorationTask |
| RestorationMaterial | 3 | 3 | — |
| RestorationTask | 6 | 4 | — |
| Restorer | 2 | 3 | — (наследник Employee) |
| Sculpture | 3 | 2 | — (наследник Artifact) |
| SecurityCamera | 4 | 4 | — |
| SecuritySystem | 5 | 9 | AccessCard, AccessLog, Incident, SecurityCamera |
| ShopItem | 4 | 3 | — |
| Showcase | 5 | 6 | — |
| StorageRoom | 5 | 5 | — |
| Textile | 3 | 3 | — (наследник Artifact) |
| Ticket | 5 | 4 | Visitor |
| TicketOffice | 4 | 4 | Ticket, Visitor |
| Tour | 6 | 5 | Guide, Visitor |
| TourBooking | 6 | 2 | — |
| Visitor | 2 | 4 | — (наследник Person) |
| VisitorFeedback | 4 | 3 | Visitor |
| VisitorGroup | 5 | 5 | Guide, Visitor |
| Weapon | 3 | 2 | — (наследник Artifact) |

Консольный интерфейс отделён от предметной области и не входит в итоговую статистику:

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| ConsoleApp | 9 | 24 | AlarmSystem, ClimateLog, FeedbackBoard, Museum, RestorationLab, SecuritySystem, TicketOffice, Tour, Visitor |

### Исключения (27)

Все наследуются от `MuseumException`, а он — от `std::runtime_error`.

- MuseumException — базовый класс всех исключений музея
- InvalidPersonException — неверные данные человека или сотрудника
- InvalidAddressException — пустое поле адреса или неверный почтовый индекс
- InvalidMembershipException — неверные параметры абонемента
- InvalidExhibitException — неверные данные экспоната или хранилища
- ExhibitNotFoundException — экспонат не найден
- InvalidConditionException — оценка состояния вне диапазона 0–100
- DepartmentNotFoundException — отдел не найден
- InvalidDepartmentException — неверные данные отдела
- RestorationException — ошибка в процессе реставрации
- InvalidTicketException — неверные данные билета или кассы
- TicketSoldOutException — билеты или места закончились
- BookingException — ошибка бронирования экскурсии или аудиогида
- InvalidBudgetException — неверные данные бюджета, расхода, счёта или гранта
- BudgetExceededException — расход превышает остаток бюджета
- LoanException — неверные сроки или продление передачи экспоната
- SecurityException — неверная операция системы безопасности
- AccessDeniedException — карта неактивна или уровень доступа мал
- InvalidRatingException — оценка вне диапазона 1–5
- InvalidExhibitionException — неверные параметры выставки
- InvalidShopItemException — неверные товар, цена, остаток или продажа
- ClimateException — неправдоподобная температура или нет измерений
- InsuranceException — неверные полис, выплата или продление
- LibraryException — неверная книга или операция библиотеки
- ResearchException — ошибка в публикации или проекте
- FeedbackException — доска отзывов переполнена или отзыв пуст
- FacilityException — неверная операция кафе или парковки

### Итоговая статистика

| Показатель | Значение |
|---|---|
| Классы (без исключений и консоли) | 58 |
| Поля | 227 |
| Поведения | 238 |
| Ассоциации | 38 |
| Исключения | 27 |
