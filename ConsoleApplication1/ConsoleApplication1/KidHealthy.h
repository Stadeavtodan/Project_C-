#pragma once
#include "Vouchers.h"
class KidHealthy : public Vouchers
{
	int age;
	bool birthRegistration;
	string sex;

public:
	KidHealthy();
	KidHealthy(string lastName, string residenceName, int hotelRoom, string typeOfResidence,
		const Date& arrivalDate, const Date& departureDate, int personQuantity, double price,
		int age, bool birthRegistration, string sex);

	~KidHealthy();

	void setAge(int age);
	void setBirthRegistration(bool birthRegistration);

	int getAge()const;
	bool getBirthRegistration()const;
	string getSex()const;

	void showInfo() const override;
	bool checkDocuments() const override;
	double calculateFinalPrice() override;

	VoucherType getType() const override;
	void save(ofstream& out) const override;
	void load(ifstream& in) override;
};

