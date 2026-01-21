#include <iostream>
#include "VoucherManager.h"
#include "AbroadVouchers.h"
#include "Sanatorium.h"
#include "KidHealthy.h"
#include "Date.h"
using namespace std;

int main() {
    VoucherManager manager;

    int choice;
    do {
        cout << "\n===== Voucher Manager Menu =====\n";
        cout << "1. Add Abroad Voucher\n";
        cout << "2. Add Sanatorium Voucher\n";
        cout << "3. Add Kid Healthy Voucher\n";
        cout << "4. Show all Vouchers\n";
        cout << "5. Remove Voucher by Code\n";
        cout << "6. Edit Voucher by Code\n";
        cout << "7. Find Vouchers by Price\n";
        cout << "8. Find Vouchers by Date\n";
        cout << "9. Sort Vouchers by price\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string lastName, residenceName;
            int room, quantity;
            double price;
            bool passport, insurance;
            Date arrival, departure;

            cout << "Last name: "; cin >> lastName;
            cout << "Residence name: "; cin >> residenceName;
            cout << "Hotel room: "; cin >> room;
            cout << "Person quantity: "; cin >> quantity;
            cout << "Price: "; cin >> price;
            cout << "Arrival date (d m y): "; cin >> arrival;
            cout << "Departure date (d m y): "; cin >> departure;
            cout << "Has international passport (1/0): "; cin >> passport;
            cout << "Has insurance (1/0): "; cin >> insurance;

            manager.addVoucher(make_shared<AbroadVouchers>(
                lastName, residenceName, room, "Abroad",
                arrival, departure, quantity, price, passport, insurance
            ));
            break;
        }
        case 2: {
            string lastName, residenceName, medPolis, diagnosis;
            int room, quantity;
            double price;
            bool refferal;
            Date arrival, departure;

            cout << "Last name: "; cin >> lastName;
            cout << "Residence name: "; cin >> residenceName;
            cout << "Hotel room: "; cin >> room;
            cout << "Person quantity: "; cin >> quantity;
            cout << "Price: "; cin >> price;
            cout << "Arrival date (d m y): "; cin >> arrival;
            cout << "Departure date (d m y): "; cin >> departure;
            cout << "Med polis: "; cin >> medPolis;
            cout << "Diagnosis: "; cin >> diagnosis;
            cout << "Has referral (1/0): "; cin >> refferal;

            manager.addVoucher(make_shared<Sanatorium>(
                lastName, residenceName, room, "Sanatorium",
                arrival, departure, quantity, price, medPolis, diagnosis, refferal
            ));
            break;
        }
        case 3: {
            string lastName, residenceName, sex;
            int room, quantity, age;
            double price;
            bool birthReg;
            Date arrival, departure;

            cout << "Last name: "; cin >> lastName;
            cout << "Residence name: "; cin >> residenceName;
            cout << "Hotel room: "; cin >> room;
            cout << "Person quantity: "; cin >> quantity;
            cout << "Price: "; cin >> price;
            cout << "Arrival date (d m y): "; cin >> arrival;
            cout << "Departure date (d m y): "; cin >> departure;
            cout << "Age: "; cin >> age;
            cout << "Birth registration (1/0): "; cin >> birthReg;
            cout << "Sex: "; cin >> sex;

            manager.addVoucher(make_shared<KidHealthy>(
                lastName, residenceName, room, "Kid Healthy",
                arrival, departure, quantity, price, age, birthReg, sex
            ));
            break;
        }
        case 4:
            cout << "\n===========================================\n";
            manager.showVouchers();
            cout << "\n===========================================\n";
            break;

        case 5: {
            long code;
            cout << "Enter voucher code to remove: ";
            cin >> code;
            if (manager.removeByCode(code))
                cout << "Voucher removed.\n";
            else
                cout << "Voucher not found.\n";
            break;
        }

        case 6: {
            long code;
            cout << "Enter voucher code to edit: ";
            cin >> code;
            if (!manager.editByCode(code))
                cout << "Voucher not found.\n";
            break;
        }

        case 7: {
            double min, max;
            cout << "Enter min price: "; cin >> min;
            cout << "Enter max price: "; cin >> max;
            manager.findByPrice(min, max);
            break;
        }

        case 8: {
            Date from, to;
            cout << "Enter start date (d m y): "; cin >> from;
            cout << "Enter end date (d m y): "; cin >> to;
            manager.findByDate(from, to);
            break;
        }
        case 9: {
            sort(manager.getVoucher().begin(), manager.getVoucher().end(), [](
                const shared_ptr<Vouchers>& a, const shared_ptr<Vouchers>& b) {
                    return a->getPrice() < b->getPrice();
                });
            cout << "Vouchers sorted by price\n";
            manager.showVouchers();
            break;
        }

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
