#pragma once
#include "Vouchers.h"
class AbroadVouchers : public Vouchers
{
	bool internationalPassport;
	bool insurance;

public:
	AbroadVouchers();
	AbroadVouchers(string lastName, string residenceName, int hotelRoom, string typeOfResidence,
		const Date& arrivalDate, const Date& departureDate, int personQuantity, double price,
		bool internationalPassport, bool insurance);

	~AbroadVouchers();

	void setInternationalPassport(bool internationalPassport);
	void setInsurance(bool insurance);

	bool getInternationalPassport()const;
	bool getInsurance()const;

	void showInfo() const override;
	bool checkDocuments()const override;
	double calculateFinalPrice() override;

	VoucherType getType() const override;
	void save(ofstream& out) const override;
	void load(ifstream& in) override;
};