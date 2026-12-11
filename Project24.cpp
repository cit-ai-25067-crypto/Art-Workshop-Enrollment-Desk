#include "Project24.h"

namespace project01 {

// ===== GroupSize =====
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

// ===== Learner =====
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

// ===== MaterialStore =====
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

// ===== ArtWorkshop =====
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

// ===== DrawingWorkshop =====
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

// ===== ClayWorkshop =====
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

// ===== EnrollmentDesk =====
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
