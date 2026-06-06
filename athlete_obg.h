#ifndef ATHLETE_OBG
#define ATHLETE_OBG

#include <string>
#include <iostream>

/**
 * @brief Класс, представляющий спортсмена
 * @details Хранит информацию о спортсмене: имя, возраст, рост, вес и вид спорта.
 *          Предоставляет методы доступа к данным и перегруженные операторы сравнения.
 */
class athlete_obg
{
private:
    std::string name;      ///< Имя спортсмена
    int age;               ///< Возраст спортсмена
    int height;            ///< Рост спортсмена (в см)
    int weight;            ///< Вес спортсмена (в кг)
    std::string sport_type; ///< Вид спорта
    
public:
    /**
     * @brief Конструктор по умолчанию
     */
    athlete_obg() = default;
    
    /**
     * @brief Конструктор с параметрами
     * @param name Имя спортсмена
     * @param age Возраст спортсмена
     * @param height Рост спортсмена
     * @param weight Вес спортсмена
     * @param sport_type Вид спорта
     */
    athlete_obg(std::string name, int age, int height, int weight, std::string sport_type);
    
    /**
     * @brief Деструктор по умолчанию
     */
    ~athlete_obg() = default;

    //--- Getters ---
    /**
     * @brief Получить имя спортсмена
     * @return Имя спортсмена
     */
    std::string getName() const;
    
    /**
     * @brief Получить возраст спортсмена
     * @return Возраст спортсмена
     */
    int getAge() const;
    
    /**
     * @brief Получить рост спортсмена
     * @return Рост спортсмена в см
     */
    int getHeight() const;
    
    /**
     * @brief Получить вес спортсмена
     * @return Вес спортсмена в кг
     */
    int getWeight() const;
    
    /**
     * @brief Получить вид спорта
     * @return Вид спорта
     */
    std::string getSportType() const;

    //--- Setters ---
    /**
     * @brief Установить имя спортсмена
     * @param newName Новое имя
     */
    void setName(const std::string& newName);
    
    /**
     * @brief Установить возраст спортсмена
     * @param newAge Новый возраст
     */
    void setAge(int newAge);
    
    /**
     * @brief Установить рост спортсмена
     * @param newHeight Новый рост
     */
    void setHeight(int newHeight);
    
    /**
     * @brief Установить вес спортсмена
     * @param newWeight Новый вес
     */
    void setWeight(int newWeight);
    
    /**
     * @brief Установить вид спорта
     * @param newSportType Новый вид спорта
     */
    void setSportType(const std::string& newSportType);

    //--- Operators ---
    /**
     * @brief Оператор равенства
     * @param athlete Спортсмен для сравнения
     * @return true если спортсмены равны (совпадают вид спорта, имя и возраст)
     */
    bool operator==(const athlete_obg& athlete) const;
    
    /**
     * @brief Оператор неравенства
     * @param athlete Спортсмен для сравнения
     * @return true если спортсмены не равны
     */
    bool operator!=(const athlete_obg& athlete) const;
    
    /**
     * @brief Оператор "меньше"
     * @details Сравнение выполняется по: виду спорта, затем по имени, затем по возрасту
     * @param athlete Спортсмен для сравнения
     * @return true если текущий спортсмен меньше переданного
     */
    bool operator<(const athlete_obg& athlete) const;
    
    /**
     * @brief Оператор "больше"
     * @param athlete Спортсмен для сравнения
     * @return true если текущий спортсмен больше переданного
     */
    bool operator>(const athlete_obg& athlete) const;
    
    /**
     * @brief Оператор "меньше или равно"
     * @param athlete Спортсмен для сравнения
     * @return true если текущий спортсмен меньше или равен переданному
     */
    bool operator<=(const athlete_obg& athlete) const;
    
    /**
     * @brief Оператор "больше или равно"
     * @param athlete Спортсмен для сравнения
     * @return true если текущий спортсмен больше или равен переданному
     */
    bool operator>=(const athlete_obg& athlete) const;
};

/**
 * @brief Оператор вывода в поток
 * @param stream Выходной поток
 * @param athlete Спортсмен для вывода
 * @return Ссылка на поток
 */
std::ostream& operator<<(std::ostream& stream, const athlete_obg& athlete);

/**
 * @brief Оператор ввода из потока
 * @param stream Входной поток
 * @param athlete Спортсмен для заполнения
 * @return Ссылка на поток
 */
std::istream& operator>>(std::istream& stream, athlete_obg& athlete);

#endif