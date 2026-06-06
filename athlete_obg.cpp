#include "athlete_obg.h"

//athlete_obg::athlete_obg() : name(""), age(0), height(0), weight(0), sport_type("") {}

athlete_obg::athlete_obg(std::string name, int age, int height, int weight, std::string sport_type) : 
    name(name), age(age), height(height), weight(weight), sport_type(sport_type) { }

//---get---
std::string athlete_obg::getName() const
{
    return name;
}

int athlete_obg::getAge() const
{
    return age;
}

int athlete_obg::getHeight() const
{
    return height;
}

int athlete_obg::getWeight() const
{
    return weight;
}

std::string athlete_obg::getSportType() const
{
    return sport_type;
}

//---set--
void athlete_obg::setName(const std::string& newName)
{
    name = newName;
}

void athlete_obg::setAge(int newAge)
{
    age = newAge;
}

void athlete_obg::setHeight(int newHeight)
{
    height = newHeight;
}

void athlete_obg::setWeight(int newWeight)
{
    weight = newWeight;
}
    
void athlete_obg::setSportType(const std::string& newSportType)
{
    sport_type = newSportType;
}

bool athlete_obg::operator==(const athlete_obg& athlete) const
{
    if (sport_type != athlete.sport_type) return false;
    else if (name != athlete.name) return false;
    else if (age != athlete.age) return false;
    else return true;
}

bool athlete_obg::operator!=(const athlete_obg& athlete) const
{
    return !(*this == athlete);
}

bool athlete_obg::operator<(const athlete_obg& athlete) const
{
    if (sport_type < athlete.sport_type) return true;
    if (sport_type != athlete.sport_type) return false;
    if (name < athlete.name) return true;
    if (name != athlete.name) return false;
    if (age < athlete.age) return true;
    return false;
    
}

bool athlete_obg::operator<=(const athlete_obg& athlete) const
{
    return !(*this > athlete);
}

bool athlete_obg::operator>(const athlete_obg& athlete) const
{
    if (sport_type > athlete.sport_type) return true;
    if (sport_type != athlete.sport_type) return false;
    if (name > athlete.name) return true;
    if (name != athlete.name) return false;
    if (age > athlete.age) return true;
    return false;
}

bool athlete_obg::operator>=(const athlete_obg& athlete) const
{
    return !(*this < athlete);
}

std::ostream& operator<<(std::ostream& stream, const athlete_obg& athlete)
{
    stream << athlete.getName() << ';';
    stream << athlete.getAge() << ';';
    stream << athlete.getHeight() << ';';
    stream << athlete.getWeight() << ';';
    stream << athlete.getSportType() << ';';
    return stream;
}

std::istream& operator>>(std::istream& stream, athlete_obg& athlete)
{
    std::string input;
    std::getline(stream, input, ';');
    athlete.setName(input);
    std::getline(stream, input, ';');
    athlete.setAge(stoi(input));
    std::getline(stream, input, ';');
    athlete.setHeight(stoi(input));
    std::getline(stream, input, ';');
    athlete.setWeight(stoi(input));
    std::getline(stream, input, ';');
    athlete.setSportType(input);
    std::getline(stream, input, '\n');
    return stream;
}