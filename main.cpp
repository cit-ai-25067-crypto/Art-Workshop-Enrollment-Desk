#include <iostream>
#include <string>

// ===== GroupSize =====
namespace project01 {

class GroupSize {
public:
    GroupSize();
    explicit GroupSize(int value);

    static bool isValid(int value);

    bool setValue(int value);
    int value() const;

    bool operator==(const GroupSize& other) const;

private:
    int value_;
};

inline std::ostream& operator<<(std::ostream& os, const GroupSize& size) {
    return os << size.value();
}

namespace {
const int kMinSize = 1;
const int kMaxSize = 5;
}

GroupSize::GroupSize() : value_(kMinSize) {}

GroupSize::GroupSize(int value)
    : value_(isValid(value) ? value : kMinSize) {}

bool GroupSize::isValid(int value) {
    return value >= kMinSize && value <= kMaxSize;
}

bool GroupSize::setValue(int value) {
    if (!isValid(value)) {
        return false;
    }
    value_ = value;
    return true;
}

int GroupSize::value() const {
    return value_;
}

bool GroupSize::operator==(const GroupSize& other) const {
    return value_ == other.value_;
}

} // namespace project01

// ===== Learner =====
namespace project01 {

class Learner {
public:
    Learner();
    Learner(int id, const std::string& name);

    int id() const;
    const std::string& name() const;

private:
    int id_;
    std::string name_;
};

Learner::Learner() : id_(0), name_("Unknown") {}

Learner::Learner(int id, const std::string& name)
    : id_(id > 0 ? id : 0),
      name_(name.empty() ? "Unknown" : name) {}

int Learner::id() const {
    return id_;
}

const std::string& Learner::name() const {
    return name_;
}

} // namespace project01

// ===== MaterialStore =====
namespace project01 {

class MaterialStore {
public:
    MaterialStore(int paper, int clay);
    ~MaterialStore();

    int paper() const;
    int clay() const;

    bool canProvide(int paperNeed, int clayNeed) const;
    bool take(int paperNeed, int clayNeed);

private:
    int paper_;
    int clay_;
};

MaterialStore::MaterialStore(int paper, int clay)
    : paper_(paper), clay_(clay) {
    std::cout << "[MaterialStore ctor]\n";
}

MaterialStore::~MaterialStore() {
    std::cout << "[MaterialStore dtor]\n";
}

int MaterialStore::paper() const {
    return paper_;
}

int MaterialStore::clay() const {
    return clay_;
}

bool MaterialStore::canProvide(int paperNeed, int clayNeed) const {
    return paperNeed >= 0 && clayNeed >= 0 &&
           paperNeed <= paper_ && clayNeed <= clay_;
}

bool MaterialStore::take(int paperNeed, int clayNeed) {
    if (!canProvide(paperNeed, clayNeed)) {
        return false;
    }
    paper_ -= paperNeed;
    clay_ -= clayNeed;
    return true;
}

} // namespace project01

// ===== ArtWorkshop =====
namespace project01 {

class ArtWorkshop {
public:
    ArtWorkshop();
    ArtWorkshop(int id, const std::string& title, int remainingPlaces);
    virtual ~ArtWorkshop();

    int id() const;
    const std::string& title() const;
    int remainingPlaces() const;

    bool reservePlaces(int count);

    virtual void show() const;

private:
    int id_;
    std::string title_;
    int remainingPlaces_;
};

class DrawingWorkshop : public ArtWorkshop {
public:
    DrawingWorkshop(int id, const std::string& title, int places,
                    const std::string& theme);

    void show() const override;

private:
    std::string theme_;
};

class ClayWorkshop : public ArtWorkshop {
public:
    ClayWorkshop(int id, const std::string& title, int places,
                 const std::string& objectToMake);

    void show() const override;

private:
    std::string objectToMake_;
};

ArtWorkshop::ArtWorkshop()
    : id_(0), title_("Unknown"), remainingPlaces_(0) {
    std::cout << "[ArtWorkshop ctor] default\n";
}

ArtWorkshop::ArtWorkshop(int id, const std::string& title, int remainingPlaces)
    : id_(id), title_(title.empty() ? "Unknown" : title),
      remainingPlaces_(remainingPlaces) {
    std::cout << "[ArtWorkshop ctor] id " << id_ << "\n";
}

ArtWorkshop::~ArtWorkshop() {
    std::cout << "[ArtWorkshop dtor] id " << id_ << "\n";
}

int ArtWorkshop::id() const {
    return id_;
}

const std::string& ArtWorkshop::title() const {
    return title_;
}

int ArtWorkshop::remainingPlaces() const {
    return remainingPlaces_;
}

bool ArtWorkshop::reservePlaces(int count) {
    if (count <= 0 || count > remainingPlaces_) {
        return false;
    }
    remainingPlaces_ -= count;
    return true;
}

void ArtWorkshop::show() const {
    std::cout << "Workshop #" << id_ << " | " << title_
              << " | places left: " << remainingPlaces_ << "\n";
}

DrawingWorkshop::DrawingWorkshop(int id, const std::string& title, int places,
                                 const std::string& theme)
    : ArtWorkshop(id, title, places),
      theme_(theme.empty() ? "Unknown" : theme) {
    std::cout << "[DrawingWorkshop ctor]\n";
}

void DrawingWorkshop::show() const {
    ArtWorkshop::show();
    std::cout << "  type: Drawing | theme: " << theme_ << "\n";
}

ClayWorkshop::ClayWorkshop(int id, const std::string& title, int places,
                           const std::string& objectToMake)
    : ArtWorkshop(id, title, places),
      objectToMake_(objectToMake.empty() ? "Unknown" : objectToMake) {
    std::cout << "[ClayWorkshop ctor]\n";
}

void ClayWorkshop::show() const {
    ArtWorkshop::show();
    std::cout << "  type: Clay | object to make: " << objectToMake_ << "\n";
}

} // namespace project01

// ===== EnrollmentDesk =====
namespace project01 {

class EnrollmentDesk {
public:
    static const int kMaxWorkshops = 5;

    EnrollmentDesk(const Learner& booker, const MaterialStore& store);
    ~EnrollmentDesk();

    bool addWorkshop(ArtWorkshop* workshop);

    bool enroll(int workshopId);
    bool enroll(int workshopId, int people);

    void showRecords() const;
    void showTotals() const;

    static int groupEnrollmentCount();

private:
    ArtWorkshop* findWorkshop(int workshopId) const;

    const Learner& booker_;
    MaterialStore store_;
    ArtWorkshop* workshops_[kMaxWorkshops];
    int workshopCount_;

    static int groupEnrollments;
};

int EnrollmentDesk::groupEnrollments = 0;

EnrollmentDesk::EnrollmentDesk(const Learner& booker, const MaterialStore& store)
    : booker_(booker), store_(store), workshopCount_(0) {
    for (int i = 0; i < kMaxWorkshops; ++i) {
        workshops_[i] = nullptr;
    }
    std::cout << "[EnrollmentDesk ctor]\n";
}

EnrollmentDesk::~EnrollmentDesk() {
    std::cout << "[EnrollmentDesk dtor]\n";
}

bool EnrollmentDesk::addWorkshop(ArtWorkshop* workshop) {
    if (workshop == nullptr || workshop->id() <= 0) {
        return false;
    }
    if (workshopCount_ >= kMaxWorkshops) {
        return false;
    }
    if (findWorkshop(workshop->id()) != nullptr) {
        return false;
    }
    workshops_[workshopCount_++] = workshop;
    return true;
}

ArtWorkshop* EnrollmentDesk::findWorkshop(int workshopId) const {
    for (int i = 0; i < workshopCount_; ++i) {
        if (workshops_[i]->id() == workshopId) {
            return workshops_[i];
        }
    }
    return nullptr;
}

bool EnrollmentDesk::enroll(int workshopId) {
    return enroll(workshopId, 1);
}

bool EnrollmentDesk::enroll(int workshopId, int people) {
    if (!GroupSize::isValid(people)) {
        return false;
    }
    GroupSize size(people);

    ArtWorkshop* workshop = findWorkshop(workshopId);
    if (workshop == nullptr) {
        return false;
    }

    int paperNeed = 0;
    int clayNeed = 0;
    if (dynamic_cast<DrawingWorkshop*>(workshop) != nullptr) {
        paperNeed = 2 * size.value();
    } else if (dynamic_cast<ClayWorkshop*>(workshop) != nullptr) {
        clayNeed = 3 * size.value();
    } else {
        return false;
    }

    if (size.value() > workshop->remainingPlaces()) {
        return false;
    }
    if (!store_.canProvide(paperNeed, clayNeed)) {
        return false;
    }

    workshop->reservePlaces(size.value());
    store_.take(paperNeed, clayNeed);
    ++groupEnrollments;

    std::cout << "Accepted " << size.value() << " place(s) for "
              << booker_.name() << "\n";
    return true;
}

void EnrollmentDesk::showRecords() const {
    for (int i = 0; i < workshopCount_; ++i) {
        workshops_[i]->show();
    }
}

void EnrollmentDesk::showTotals() const {
    std::cout << "Paper sheets: " << store_.paper()
              << " | Clay units: " << store_.clay()
              << " | groupEnrollments: " << groupEnrollments << "\n";
}

int EnrollmentDesk::groupEnrollmentCount() {
    return groupEnrollments;
}

} // namespace project01

// ===== main =====
using namespace project01;

void printWorkshop(const ArtWorkshop& workshop) {
    workshop.show();
}

int main() {
    std::string bookerName;
    std::cout << "Enter the learner name: ";
    std::getline(std::cin, bookerName);
    Learner booker(1, bookerName);

    // نطاق داخلي: تتبع البناء والهدم
    {
        std::cout << "--- inner scope start ---\n";
        MaterialStore tempStore(1, 1);
        EnrollmentDesk tempDesk(booker, tempStore);
        std::cout << "--- inner scope end ---\n";
    }

    // الكائنات تعيش أطول من المكتب
    DrawingWorkshop drawing(1, "Drawing Workshop", 4, "General");
    ClayWorkshop clay(2, "Clay Workshop", 6, "Bowl");
    MaterialStore store(10, 9);
    EnrollmentDesk desk(booker, store);
    desk.addWorkshop(&drawing);
    desk.addWorkshop(&clay);

    // نسخ القيمة: تغيير النسخة ما يغير الأصل
    GroupSize original(3);
    GroupSize copy = original;
    copy.setValue(5);
    std::cout << "original: " << original << " | copy: " << copy << "\n";

    std::cout << "GroupSize(2) == GroupSize(2): "
              << (GroupSize(2) == GroupSize(2) ? "true" : "false") << "\n";

    // المثال الرقمي
    std::cout << "\n== Numerical example ==\n";
    std::cout << "Enroll 3 learners in drawing: "
              << (desk.enroll(1, 3) ? "accepted" : "rejected") << "\n";
    desk.showTotals();
    printWorkshop(drawing);

    // الفحص الإضافي الأول
    std::cout << "\n== Extra check 1: 2 more learners in drawing ==\n";
    std::cout << (desk.enroll(1, 2) ? "accepted" : "rejected") << "\n";

    // الفحص الإضافي الثاني
    std::cout << "\n== Extra check 2: one clay learner ==\n";
    desk.showTotals();
    std::cout << (desk.enroll(2) ? "accepted" : "rejected") << "\n";
    desk.showTotals();

    // رفض التكرار
    std::cout << "\n== Duplicate ID refusal ==\n";
    std::cout << (desk.addWorkshop(&drawing) ? "added" : "refused") << "\n";

    // تقرير وقت التشغيل
    std::cout << "\n== Runtime report ==\n";
    desk.showRecords();

    // الشريحة (slicing)
    ArtWorkshop sliced = drawing;
    std::cout << "Sliced copy (base only): ";
    sliced.show();

    // القائمة
    int choice = 0;
    while (true) {
        std::cout << "\n1) Show records  2) Perform operation  3) Show totals  4) Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            break;
        }
        if (choice == 1) {
            desk.showRecords();
        } else if (choice == 2) {
            int id = 0;
            int people = 0;
            std::cout << "Workshop id: ";
            std::cin >> id;
            std::cout << "People (1-5): ";
            std::cin >> people;
            std::cout << (desk.enroll(id, people) ? "Success\n" : "Refused\n");
        } else if (choice == 3) {
            desk.showTotals();
        } else if (choice == 4) {
            break;
        }
    }
    return 0;
}
