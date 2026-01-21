#include "Sanatorium.h"

Sanatorium::Sanatorium()
{
    medPolis = "undefined";
    diagnosis = "undefined";
    refferal = false;
}

Sanatorium::Sanatorium(string lastName, string residenceName, int hotelRoom,
    string typeOfResidence, const Date& arrivalDate, const Date& departureDate,
    int personQuantity, double price, string medPolis, string diagnosis, bool refferal)
    :Vouchers(lastName, residenceName, hotelRoom, typeOfResidence, arrivalDate,
        departureDate, personQuantity, price)
{
    this->medPolis = medPolis;
    this->diagnosis = diagnosis;
    this->refferal = refferal;
}

Sanatorium::~Sanatorium()
{
    cout << "Delete Sanatorium\n";
}

void Sanatorium::setMedPolis(string medPolis)
{
    this->medPolis = medPolis;
}

void Sanatorium::setDiagnosis(string diagnosis)
{
    this->diagnosis = diagnosis;
}

void Sanatorium::setRefferal(bool refferal)
{
    this->refferal = refferal;
}

string Sanatorium::getMedPolis() const
{
    return medPolis;
}

string Sanatorium::getDiagnosis() const
{
    return diagnosis;
}

bool Sanatorium::getRefferal() const
{
    return refferal;
}

void Sanatorium::showInfo() const
{
    cout << "\nSanatorium" << endl;
    Vouchers::showInfo();
    cout << "Med polis: " << medPolis << endl;
    cout << "Diagnosis: " << diagnosis << endl;
    cout << "Refferal: " << false << endl;
}

bool Sanatorium::checkDocuments() const
{
    if (refferal == true) {
        cout << "The are all the documents\n";
        return true;
    }
    else {
        cout << "Not enough documents, do calculate final price to buy insufficient documents\n";
        return false;
    }
}

double Sanatorium::calculateFinalPrice()
{
    if (refferal == false) {
        price += 100;
        cout << "The price was increased by 100\n";
        refferal = true;
    }
    return price;
}

VoucherType Sanatorium::getType() const
{
    return VoucherType::Sanatorium;
}

void Sanatorium::save(ofstream& out) const
{
    Vouchers::save(out);

    size_t len = medPolis.size();
    out.write((char*)&len, sizeof(len));
    out.write(medPolis.c_str(), len);

    len = diagnosis.size();
    out.write((char*)&len, sizeof(len));
    out.write(diagnosis.c_str(), len);

    out.write((char*)&refferal, sizeof(refferal));
}

void Sanatorium::load(ifstream& in)
{
    Vouchers::load(in);

    size_t len;
    char buffer[256];

    in.read((char*)&len, sizeof(len));
    in.read(buffer, len);
    buffer[len] = '\0';
    medPolis = buffer;

    in.read((char*)&len, sizeof(len));
    in.read(buffer, len);
    buffer[len] = '\0';
    diagnosis = buffer;

    in.read((char*)&refferal, sizeof(refferal));
}
