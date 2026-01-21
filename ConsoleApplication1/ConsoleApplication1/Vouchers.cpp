#include "Vouchers.h"

long int Vouchers::nextVoucherCode = 0;

Vouchers::Vouchers()
	: arrivalDate(1, 1, 1970),
	  departureDate(1, 1, 1970)
{
	voucherCode = ++nextVoucherCode;
	lastName = "undefined";
	residenceName = "undefined";
	hotelRoom = 0;
	typeOfResidence = "undefined";
	personQuantity = 0;
	price = 0;
}

Vouchers::Vouchers(string lastName, string residenceName, int hotelRoom, 
	string typeOfResidence, const Date& arrivalDate, const Date& departureDate, 
	int personQuantity, double price)

	: voucherCode(++nextVoucherCode)
{
	this->lastName = lastName;
	this->residenceName = residenceName;
	this->hotelRoom = hotelRoom;
	this->typeOfResidence = typeOfResidence;
	this->arrivalDate = arrivalDate;
	this->departureDate = departureDate;
	this->personQuantity = personQuantity;
	this->price = price;
}

Vouchers::~Vouchers()
{

}

void Vouchers::setLastName(string lastName)
{
	this->lastName = lastName;
}

void Vouchers::setArrivalDate(const Date& arrivalDate)
{
	this->arrivalDate = arrivalDate;
}

void Vouchers::setDepartureDate(const Date& departureDate)
{
	this->departureDate = departureDate;
}

void Vouchers::setPersonQuantity(int personQuantity)
{
	this->personQuantity = personQuantity;
}

void Vouchers::setPrice(double price)
{
	this->price = price;
}

long int Vouchers::getVoucherCode() const
{
	return voucherCode;
}

string Vouchers::getLastName() const
{
	return lastName;
}

string Vouchers::getResidenceName() const
{
	return residenceName;
}

int Vouchers::getHotelRoom() const
{
	return hotelRoom;
}

string Vouchers::getTypeOfResidence() const
{
	return typeOfResidence;
}

Date Vouchers::getArrivalDate() const
{
	return arrivalDate;
}

Date Vouchers::getDepartureDate() const
{
	return departureDate;
}

int Vouchers::getPersonQuantity() const
{
	return personQuantity;
}

double Vouchers::getPrice()
{
	return calculateFinalPrice();
}

void Vouchers::showInfo() const
{
	cout << "Voucher code: " << voucherCode << endl;
	cout << "Last name: " << lastName << endl;
	cout << "Residence name: " << residenceName << endl;
	cout << "Hotel room: " << hotelRoom << endl;
	cout << "Type of residence: " << typeOfResidence << endl;
	cout << "Arrival date: " << arrivalDate << endl;
	cout << "Departure date: " << departureDate << endl;
	cout << "Person quantity: " << personQuantity << endl;
	cout << "Price: " << price << endl;
}

bool Vouchers::checkDocuments() const
{
	return true;
}

double Vouchers::calculateFinalPrice()
{
	return price;
}

VoucherType Vouchers::getType() const
{
	return VoucherType::Voucher;
}

void Vouchers::save(ofstream& out) const
{
	out.write((char*)&voucherCode, sizeof(voucherCode));

	size_t len;

	len = lastName.size();
	out.write((char*)&len, sizeof(len));
	out.write(lastName.c_str(), len);

	len = residenceName.size();
	out.write((char*)&len, sizeof(len));
	out.write(residenceName.c_str(), len);

	len = typeOfResidence.size();
	out.write((char*)&len, sizeof(len));
	out.write(typeOfResidence.c_str(), len);

	out.write((char*)&hotelRoom, sizeof(hotelRoom));
	out.write((char*)&personQuantity, sizeof(personQuantity));
	out.write((char*)&price, sizeof(price));

	arrivalDate.save(out);
	departureDate.save(out);
}

void Vouchers::load(ifstream& in)
{
	in.read((char*)&voucherCode, sizeof(voucherCode));
	size_t len;
	char buffer[256];

	in.read((char*)&len, sizeof(len));
	in.read(buffer, len);
	buffer[len] = '\0';
	lastName = buffer;

	in.read((char*)&len, sizeof(len));
	in.read(buffer, len);
	buffer[len] = '\0';
	residenceName = buffer;

	in.read((char*)&len, sizeof(len));
	in.read(buffer, len);
	buffer[len] = '\0';
	typeOfResidence = buffer;

	in.read((char*)&hotelRoom, sizeof(hotelRoom));
	in.read((char*)&personQuantity, sizeof(personQuantity));
	in.read((char*)&price, sizeof(price));

	arrivalDate.load(in);
	departureDate.load(in);
}
