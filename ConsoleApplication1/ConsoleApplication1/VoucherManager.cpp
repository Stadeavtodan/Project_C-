#include "VoucherManager.h"

VoucherManager::VoucherManager()
{
    cout << "Saving " << vouchers.size() << " vouchers\n";

    
    ifstream in("vouchers5.dat", ios::binary);

    if (!in) {
        cout << "was not found in\n";
        return;
    }

    size_t count;
    in.read((char*)&count, sizeof(count));

    for (size_t i = 0; i < count; i++) {
        VoucherType type;
        in.read((char*)&type, sizeof(type));

        shared_ptr<Vouchers> v;

        if (type == VoucherType::Voucher) {
            v = make_shared<Vouchers>();
        }
        else if (type == VoucherType::Abroad) {
            v = make_shared<AbroadVouchers>();
        }
        else if (type == VoucherType::Sanatorium) {
            v = make_shared<Sanatorium>();
        }
        else if (type == VoucherType::Kid) {
            v = make_shared<KidHealthy>();
        }

        v->load(in);
        vouchers.push_back(v);
    }
}

VoucherManager::~VoucherManager()
{
    ofstream out("vouchers5.dat", ios::binary | ios::trunc);

    if (!out) {
        cout << "was not found out\n";
        return;
    }

    size_t count = vouchers.size();
    out.write((char*)&count, sizeof(count));

    for (const auto& v : vouchers) {
        VoucherType type = v->getType();
        out.write((char*)&type, sizeof(type));
        v->save(out);
    }

    out.close();
}

void VoucherManager::addVoucher(shared_ptr<Vouchers> obj)
{
    vouchers.push_back(obj);
}

bool VoucherManager::removeByCode(long int code)
{
    for (auto it = vouchers.begin(); it != vouchers.end(); ++it) {
        if ((*it)->getVoucherCode() == code) {
            vouchers.erase(it);
            return true;
        }
    }
    return false;
}

bool VoucherManager::editByCode(long int code)
{
    for (auto& v : vouchers) {
        if (v->getVoucherCode() == code) {
            int choice;
            do {
                cout << "\n--- Edit a voucher ---\n";
                cout << "1. Last name\n";
                cout << "2. Person quantity\n";
                cout << "3. Price\n";
                cout << "4. Dates\n";
                cout << "0. Exit\n";
                cout << "Your choice: ";
                cin >> choice;

                switch (choice)
                {
                case 1: {
                    string lastName;
                    cout << "New last name: ";
                    cin >> lastName;
                    v->setLastName(lastName);
                    break;
                }
                case 2: {
                    int qnty;
                    cout << "New person quantity: ";
                    cin >> qnty;
                    v->setPersonQuantity(qnty);
                    break;
                }
                case 3: {
                    double price;
                    cout << "New price: ";
                    cin >> price;
                    v->setPrice(price);
                    break;
                }
                case 4: {
                    Date a, d;
                    cout << "arrival date: ";
                    cin >> a;
                    cout << "departure date: ";
                    cin >> d;
                    v->setArrivalDate(a);
                    v->setDepartureDate(d);
                    break;
                }
                }
            } while (choice != 0);
            return true;
        }
    }
    return false;
}

vector<shared_ptr<Vouchers>> VoucherManager::findByPrice(double min, double max) const
{
    vector<shared_ptr<Vouchers>> result;

    for (const auto& v : vouchers) {
        double price = v->calculateFinalPrice();
        if (price >= min && price <= max) {
            v->showInfo();
            result.push_back(v);
        }
    }
    if (result.empty()) { cout << "There is not any vouchers in this price range"; }
    return result;
}

vector<shared_ptr<Vouchers>> VoucherManager::findByDate(const Date& from, const Date& to) const
{
    vector<shared_ptr<Vouchers>> result;

    for (const auto& v : vouchers) {
        if (v->getArrivalDate() >= from && v->getDepartureDate() <= to) {
            v->showInfo();
            result.push_back(v);
        }
    }
    if (result.empty()) { cout << "There is not any vouchers in this date range"; }
    return result;
}

void VoucherManager::showVouchers() const
{
    for (auto item : vouchers) {
        item->showInfo();
        cout << endl;
    }
}

shared_ptr<Vouchers> VoucherManager::operator[](string lastName) const
{
    for (auto item : vouchers) {
        if (item->getLastName() == lastName) {
            return item;
        }
    }
    return nullptr;
}