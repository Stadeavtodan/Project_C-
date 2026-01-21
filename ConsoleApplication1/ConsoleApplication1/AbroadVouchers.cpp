#include "AbroadVouchers.h"

AbroadVouchers::AbroadVouchers()
{
    internationalPassport = false;
    insurance = false;
}

AbroadVouchers::AbroadVouchers(string lastName, string residenceName, int hotelRoom, 
    string typeOfResidence, const Date& arrivalDate, const Date& departureDate, 
    int personQuantity, double price, bool internationalPassport, bool insurance)
    :Vouchers(lastName, residenceName, hotelRoom, typeOfResidence, arrivalDate, 
        departureDate, personQuantity, price)
{
    this->internationalPassport = internationalPassport;
    this->insurance = insurance;
}

AbroadVouchers::~AbroadVouchers()
{
    cout << "Delete Abroad Vouchers\n";
}

void AbroadVouchers::setInternationalPassport(bool internationalPassport)
{
    this->internationalPassport = internationalPassport;
}

void AbroadVouchers::setInsurance(bool insurance)
{
    this->insurance = insurance;
}

bool AbroadVouchers::getInternationalPassport() const
{
    return internationalPassport;
}

bool AbroadVouchers::getInsurance() const
{
    return insurance;
}

void AbroadVouchers::showInfo() const
{
    cout << "\nAbroad Voucher" << endl;
    Vouchers::showInfo();
    cout << "International passport: " << internationalPassport << endl;
    cout << "Insurance: " << insurance << endl;
}

bool AbroadVouchers::checkDocuments() const
{
    if (internationalPassport && insurance == true) {
        cout << "The are all the documents\n";
        return true;
    }
    else { 
        cout << "Not enough documents, do calculate final price to buy insufficient documents\n";
        return false; 
    }
}

double AbroadVouchers::calculateFinalPrice()
{
    if (internationalPassport == false) {
        price += 1760;
        cout << "The price was increased by 1760\n";
        internationalPassport = true;
    }
    if (insurance == false) {
        price *= 1.2;
        cout << "The price was increased by 20%\n";
        insurance = true;
    }
    return price;
}

VoucherType AbroadVouchers::getType() const
{
    return VoucherType::Abroad;
}

void AbroadVouchers::save(ofstream& out) const
{
    Vouchers::save(out);

    out.write((char*)&internationalPassport, sizeof(internationalPassport));
    out.write((char*)&insurance, sizeof(insurance));
}

void AbroadVouchers::load(ifstream& in)
{
    Vouchers::load(in);

    size_t len;
    char buffer[256];

    in.read((char*)&internationalPassport, sizeof(internationalPassport));
    in.read((char*)&insurance, sizeof(insurance));
}
