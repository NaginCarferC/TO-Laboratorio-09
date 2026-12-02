#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

using namespace std;

class Bullet {
protected:
    string _bulletName;
    float _speed;
    float _firePower;
    float _damagePower;
    float _direction;

public:
    Bullet() : _speed(0.0f), _firePower(0.0f), _damagePower(0.0f), _direction(0.0f) {}

    Bullet(string bulletName, float speed, float firePower, float damagePower)
        : _bulletName(bulletName),
          _speed(speed),
          _firePower(firePower),
          _damagePower(damagePower),
          _direction(0.0f) {}

    Bullet(const Bullet&) = default;
    virtual ~Bullet() = default;

    virtual unique_ptr<Bullet> clone() = 0;

    void fire(float direction) {
        _direction = direction;

        cout << "Name        : " << _bulletName << endl
             << "Speed       : " << _speed << endl
             << "FirePower   : " << _firePower << endl
             << "DamagePower : " << _damagePower << endl
             << "Direction   : " << _direction << endl << endl;
    }
};

class SimpleBullet : public Bullet {
public:
    SimpleBullet(string bulletName, float speed, float firePower, float damagePower)
        : Bullet(bulletName, speed, firePower, damagePower) {}

    unique_ptr<Bullet> clone() override {
        return make_unique<SimpleBullet>(*this);
    }
};

class GoodBullet : public Bullet {
public:
    GoodBullet(string bulletName, float speed, float firePower, float damagePower)
        : Bullet(bulletName, speed, firePower, damagePower) {}

    unique_ptr<Bullet> clone() override {
        return make_unique<GoodBullet>(*this);
    }
};

enum BulletType {
    SIMPLE,
    GOOD
};

class BulletFactory {
private:
    unordered_map<BulletType, unique_ptr<Bullet>, hash<int>> m_Bullets;

public:
    BulletFactory() {
        m_Bullets[SIMPLE] = make_unique<SimpleBullet>("Simple Bullet", 50.0f, 75.0f, 75.0f);
        m_Bullets[GOOD] = make_unique<GoodBullet>("Good Bullet", 75.0f, 100.0f, 100.0f);
    }

    unique_ptr<Bullet> createBullet(BulletType bulletType) {
        return m_Bullets[bulletType]->clone();
    }
};

int main() {
    BulletFactory bulletFactory;

    auto bullet = bulletFactory.createBullet(SIMPLE);
    bullet->fire(90.0f);

    bullet = bulletFactory.createBullet(GOOD);
    bullet->fire(100.0f);

    return 0;
}
