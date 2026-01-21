#include "KidHealthy.h"

KidHealthy::KidHealthy()
{
    age = 0;
    birthRegistration = false;
    sex = "undefined";
}

KidHealthy::KidHealthy(string lastName, string residenceName, int hotelRoom,
    string typeOfResidence, const Date& arrivalDate, const Date& departureDate,
    int personQuantity, double price, int age, bool birthRegistration, string sex)
    :Vouchers(lastName, residenceName, hotelRoom, typeOfResidence, arrivalDate,
        departureDate, personQuantity, price)
{
    this->age = age;
    this->birthRegistration = birthRegistration;
    this->sex = sex;
}

KidHealthy::~KidHealthy()
{
    cout << "Delete Kid Healthy\n";
}

void KidHealthy::setAge(int age)
{
    this->age = age;
}

void KidHealthy::setBirthRegistration(bool birthRegistration)
{
    this->birthRegistration = birthRegistration;
}

int KidHealthy::getAge() const
{
    return age;
}

bool KidHealthy::getBirthRegistration() const
{
    return birthRegistration;
}

string KidHealthy::getSex() const
{
    return sex;
}

void KidHealthy::showInfo() const
{
    cout << "\Kid Healthy" << endl;
    Vouchers::showInfo();
    cout << "Age: " << age << endl;
    cout << "Birth registration: " << birthRegistration << endl;
    cout << "Sex: " << sex << endl;

}

bool KidHealthy::checkDocuments() const
{
    if (birthRegistration == true) {
        cout << "The are all the documents\n";
        return true;
    }
    else {
        cout << "Not enough documents\n";
        return false;
    }
}

double KidHealthy::calculateFinalPrice()
{
    return price;
}

VoucherType KidHealthy::getType() const
{
    return VoucherType::Kid;
}

void KidHealthy::save(ofstream& out) const
{
    Vouchers::save(out);

    out.write((char*)&age, sizeof(age));
    out.write((char*)&birthRegistration, sizeof(birthRegistration));

    size_t len = sex.size();
    out.write((char*)&len, sizeof(len));
    out.write(sex.c_str(), len);
}

void KidHealthy::load(ifstream& in)
{
    Vouchers::load(in);

    size_t len;
    char buffer[256];

    in.read((char*)&age, sizeof(age));
    in.read((char*)&birthRegistration, sizeof(birthRegistration));

    in.read((char*)&len, sizeof(len));
    in.read(buffer, len);
    buffer[len] = '\0';
    sex = buffer;
}
