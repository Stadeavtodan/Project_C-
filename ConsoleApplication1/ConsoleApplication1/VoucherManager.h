#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <fstream>
#include "Vouchers.h"
#include "AbroadVouchers.h"
#include "Sanatorium.h"
#include "KidHealthy.h"
using namespace std;

struct OP_Voucher
{
	bool operator()(const shared_ptr<Vouchers> left, const shared_ptr<Vouchers> right)const {
		if (left->getLastName() == right->getLastName()) {
			return left->getResidenceName() < right->getResidenceName();
		}
		return left->getLastName() < right->getLastName();
	}
};

class VoucherManager
{
	vector<shared_ptr<Vouchers>> vouchers;

public:
	VoucherManager();
	~VoucherManager();

	void addVoucher(shared_ptr<Vouchers> obj);
	bool removeByCode(long int code);
	bool editByCode(long int code);
	vector<shared_ptr<Vouchers>> findByPrice(double min, double max)const;
	vector<shared_ptr<Vouchers>> findByDate(const Date& from, const Date& to)const;

	void showVouchers()const;
	shared_ptr<Vouchers> operator[](string lastName) const;

	size_t getVoucherCount()const {
		return vouchers.size();
	}

	vector<shared_ptr<Vouchers>>& getVoucher() {
		return vouchers;
	}
};

