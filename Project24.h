#ifndef PROJECT24_H
#define PROJECT24_H

#include <iostream>
#include <string>

namespace project01 {

// ===== GroupSize =====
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

// ===== Learner =====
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

// ===== MaterialStore =====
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

// ===== ArtWorkshop (base) =====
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

// ===== DrawingWorkshop (derived) =====
class DrawingWorkshop : public ArtWorkshop {
public:
    DrawingWorkshop(int id, const std::string& title, int places,
                    const std::string& theme);

    void show() const override;

private:
    std::string theme_;
};

// ===== ClayWorkshop (derived) =====
class ClayWorkshop : public ArtWorkshop {
public:
    ClayWorkshop(int id, const std::string& title, int places,
                 const std::string& objectToMake);

    void show() const override;

private:
    std::string objectToMake_;
};

// ===== EnrollmentDesk (coordinator) =====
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

} // namespace project01

#endif // PROJECT24_H
