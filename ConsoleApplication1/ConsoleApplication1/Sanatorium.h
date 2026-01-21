#pragma once
#include "Vouchers.h"
class Sanatorium : public Vouchers
{
	string medPolis;
	string diagnosis;
	bool refferal;

public:
	Sanatorium();
	Sanatorium(string lastName, string residenceName, int hotelRoom, string typeOfResidence,
		const Date& arrivalDate, const Date& departureDate, int personQuantity, double price,
		string medPolis, string diagnosis, bool refferal);

	~Sanatorium();

	void setMedPolis(string medPolis);
	void setDiagnosis(string diagnosis);
	void setRefferal(bool refferal);

	string getMedPolis()const;
	string getDiagnosis()const;
	bool getRefferal()const;

	void showInfo() const override;
	bool checkDocuments()const override;
	double calculateFinalPrice() override;

	VoucherType getType() const override;
	void save(ofstream& out) const override;
	void load(ifstream& in) override;
};