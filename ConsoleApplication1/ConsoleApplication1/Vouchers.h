#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include "Date.h"
using namespace std;

enum class VoucherType {
	Voucher = 1,
	Abroad = 2,
	Sanatorium = 3,
	Kid = 4
};

class Vouchers
{
private:
	static long int nextVoucherCode;
	long int voucherCode;
	string lastName;
	string residenceName;
	int hotelRoom;
	string typeOfResidence;
	Date arrivalDate;
	Date departureDate;
	int personQuantity;

protected:
	double price;

public:
	Vouchers();
	Vouchers(string lastName, string residenceName, int hotelRoom, string typeOfResidence,
		const Date& arrivalDate, const Date& departureDate, int personQuantity, double price);

	virtual ~Vouchers();

	void setLastName(string lastName);
	void setArrivalDate(const Date& arrivalDate);
	void setDepartureDate(const Date& departureDate);
	void setPersonQuantity(int personQuantity);
	void setPrice(double price);

	long int getVoucherCode() const;
	string getLastName() const;
	string getResidenceName() const;
	int getHotelRoom() const;
	string getTypeOfResidence() const;
	Date getArrivalDate() const;
	Date getDepartureDate() const;
	int getPersonQuantity() const;
	double getPrice();

	virtual void showInfo()const;
	virtual bool checkDocuments()const;
	virtual double calculateFinalPrice();

	virtual VoucherType getType() const;
	virtual void save(ofstream& out) const;
	virtual void load(ifstream& in);
};