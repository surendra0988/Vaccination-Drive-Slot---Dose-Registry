#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstdio>
using namespace std;
const int MAX_BENEFICIARIES = 100;
const int MAX_CAMPS = 20;
const int DOSE_GAP_DAYS = 28;
bool dateToDays(const string& date, int& result)
{
    int year, month, day;
    if (sscanf(date.c_str(), "%d-%d-%d", &year, &month, &day) != 3)
        return false;
    if (year < 1970 || month < 1 || month > 12)
        return false;
    int monthDays[] =
    {
        31,28,31,30,31,30,
        31,31,30,31,30,31
    };
    bool leap =
        (year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0);
    if (leap)
        monthDays[1] = 29;
    if (day < 1 || day > monthDays[month - 1])
        return false;

    int totalDays = 0;

    for (int y = 1970; y < year; y++)
    {
        bool isLeap =
            (y % 400 == 0) ||
            (y % 4 == 0 && y % 100 != 0);

        totalDays += isLeap ? 366 : 365;
    }
    for (int m = 1; m < month; m++)
    {
        totalDays += monthDays[m - 1];
    }
    result = totalDays + day - 1;
    return true;
}

class Beneficiary
{
public:
    int id;
    string name;

    bool registered;

    bool slotBooked;
    int bookedCampCode;
    string bookedDate;

    int doseCount;
    int lastDoseDay;

    Beneficiary()
    {
        id = 0;
        registered = false;

        slotBooked = false;
        bookedCampCode = 0;
        bookedDate = "";

        doseCount = 0;
        lastDoseDay = -1;
    }

    void registerBeneficiary(int newId, const string& newName)
    {
        id = newId;
        name = newName;
        registered = true;
    }
};

class Camp
{
private:
    int campCode;
    string campName;

    const int dailyCapacity;

    string capacityDate;
    int bookedToday;

public:
    Camp()
        : campCode(0),
          campName(""),
          dailyCapacity(0),
          capacityDate(""),
          bookedToday(0)
    {
    }

    Camp(int code, const string& name, int capacity)
        : campCode(code),
          campName(name),
          dailyCapacity(capacity),
          capacityDate(""),
          bookedToday(0)
    {
    }

    int getCode() const
    {
        return campCode;
    }

    string getName() const
    {
        return campName;
    }

    bool bookSlot(const string& date)
    {
        if (capacityDate != date)
        {
            capacityDate = date;
            bookedToday = 0;
        }

        if (bookedToday >= dailyCapacity)
            return false;

        bookedToday++;
        return true;
    }

    void showCamp() const
    {
        cout << "Camp Code: " << campCode
             << " | Name: " << campName
             << " | Daily Capacity: " << dailyCapacity
             << '\n';
    }
};

class VaccinationDrive
{
private:
    static int totalDoses;

public:
    bool giveDose(Beneficiary& person,
                  const string& date,
                  int campCode)
    {
        int currentDay;

        if (!dateToDays(date, currentDay))
        {
            cout << "Invalid date.\n";
            return false;
        }

        if (!person.registered)
        {
            cout << "Beneficiary not registered.\n";
            return false;
        }

        if (person.doseCount >= 2)
        {
            cout << "Vaccination already completed.\n";
            return false;
        }

        if (!person.slotBooked ||
            person.bookedCampCode != campCode ||
            person.bookedDate != date)
        {
            cout << "No matching slot found.\n";
            return false;
        }

        if (person.doseCount > 0 &&
            currentDay - person.lastDoseDay < DOSE_GAP_DAYS)
        {
            cout << "Minimum gap of "
                 << DOSE_GAP_DAYS
                 << " days required.\n";
            return false;
        }

        ofstream file("doses.txt", ios::app);

        if (!file)
        {
            cout << "Unable to open doses.txt\n";
            return false;
        }

        file << "Date: " << date
             << " | Camp: " << campCode
             << " | ID: " << person.id
             << " | Name: " << person.name
             << " | Dose: "
             << person.doseCount + 1
             << '\n';

        file.close();

        person.doseCount++;
        person.lastDoseDay = currentDay;

        person.slotBooked = false;
        person.bookedCampCode = 0;
        person.bookedDate = "";

        totalDoses++;

        cout << "Vaccination recorded successfully!\n";
        return true;
    }

    static void showCoverageReport(
        int beneficiaryCount,
        int campCount)
    {
        cout << "\n========== REPORT ==========\n";

        cout << "Registered Beneficiaries : "
             << beneficiaryCount << '\n';

        cout << "Vaccination Camps        : "
             << campCount << '\n';

        cout << "Total Doses Given        : "
             << totalDoses << '\n';

        cout << "============================\n";
    }
};

int VaccinationDrive::totalDoses = 0;

int main()
{
    Beneficiary beneficiaries[MAX_BENEFICIARIES];
    Camp* camps[MAX_CAMPS] = {};

    int beneficiaryCount = 0;
    int campCount = 0;

    VaccinationDrive drive;

    int choice;

    do
    {
        cout << "\n===== VACCINATION DRIVE =====\n";
        cout << "1. Create Camp\n";
        cout << "2. Register Beneficiary\n";
        cout << "3. View Camps\n";
        cout << "4. Book Slot\n";
        cout << "5. Give Dose\n";
        cout << "6. Coverage Report\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
            continue;
        }

        if (choice == 1)
        {
            if (campCount >= MAX_CAMPS)
            {
                cout << "Camp limit reached.\n";
                continue;
            }

            int code, capacity;
            string name;

            cout << "Camp Code: ";
            cin >> code;

            bool duplicate = false;

            for (int i = 0; i < campCount; i++)
            {
                if (camps[i]->getCode() == code)
                {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate)
            {
                cout << "Camp code already exists.\n";
                continue;
            }

            cout << "Camp Name: ";
            getline(cin >> ws, name);

            cout << "Daily Capacity: ";
            cin >> capacity;

            if (capacity <= 0)
            {
                cout << "Invalid capacity.\n";
                continue;
            }

            camps[campCount++] =
                new Camp(code, name, capacity);

            cout << "Camp created successfully.\n";
        }

        else if (choice == 2)
        {
            if (beneficiaryCount >= MAX_BENEFICIARIES)
            {
                cout << "Beneficiary limit reached.\n";
                continue;
            }

            int id;
            string name;

            cout << "Beneficiary ID: ";
            cin >> id;

            bool duplicate = false;

            for (int i = 0; i < beneficiaryCount; i++)
            {
                if (beneficiaries[i].id == id)
                {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate)
            {
                cout << "ID already exists.\n";
                continue;
            }

            cout << "Beneficiary Name: ";
            getline(cin >> ws, name);

            beneficiaries[beneficiaryCount]
                .registerBeneficiary(id, name);

            beneficiaryCount++;

            cout << "Beneficiary registered.\n";
        }

        else if (choice == 3)
        {
            if (campCount == 0)
            {
                cout << "No camps available.\n";
            }
            else
            {
                for (int i = 0; i < campCount; i++)
                {
                    camps[i]->showCamp();
                }
            }
        }

        else if (choice == 4)
        {
            int id, code;
            string date;
            int dayNumber;

            cout << "Beneficiary ID: ";
            cin >> id;

            cout << "Camp Code: ";
            cin >> code;

            cout << "Date (YYYY-MM-DD): ";
            cin >> date;

            if (!dateToDays(date, dayNumber))
            {
                cout << "Invalid date.\n";
                continue;
            }

            int personIndex = -1;
            int campIndex = -1;

            for (int i = 0; i < beneficiaryCount; i++)
                if (beneficiaries[i].id == id)
                    personIndex = i;

            for (int i = 0; i < campCount; i++)
                if (camps[i]->getCode() == code)
                    campIndex = i;

            if (personIndex == -1 || campIndex == -1)
            {
                cout << "Invalid ID or Camp.\n";
                continue;
            }

            Beneficiary& person =
                beneficiaries[personIndex];

            if (person.slotBooked)
            {
                cout << "Slot already booked.\n";
                continue;
            }

            if (person.doseCount > 0 &&
                dayNumber - person.lastDoseDay <
                    DOSE_GAP_DAYS)
            {
                cout << "Dose gap requirement not met.\n";
                continue;
            }

            if (camps[campIndex]->bookSlot(date))
            {
                person.slotBooked = true;
                person.bookedCampCode = code;
                person.bookedDate = date;

                cout << "Slot booked successfully.\n";
            }
            else
            {
                cout << "Camp capacity full.\n";
            }
        }

        else if (choice == 5)
        {
            int id, code;
            string date;

            cout << "Beneficiary ID: ";
            cin >> id;

            cout << "Camp Code: ";
            cin >> code;

            cout << "Vaccination Date: ";
            cin >> date;

            int personIndex = -1;

            for (int i = 0; i < beneficiaryCount; i++)
            {
                if (beneficiaries[i].id == id)
                {
                    personIndex = i;
                    break;
                }
            }

            if (personIndex == -1)
            {
                cout << "Beneficiary not found.\n";
                continue;
            }

            drive.giveDose(
                beneficiaries[personIndex],
                date,
                code
            );
        }

        else if (choice == 6)
        {
            VaccinationDrive::showCoverageReport(
                beneficiaryCount,
                campCount
            );
        }

        else if (choice == 7)
        {
            cout << "Exiting...\n";
        }

        else
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 7);

    for (int i = 0; i < campCount; i++)
    {
        delete camps[i];
    }

    return 0;
}