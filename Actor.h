#ifndef ACTOR_H_
#define ACTOR_H_

#include "GraphObject.h"

// Students:  Add code to this file, Actor.cpp, StudentWorld.h, and StudentWorld.cpp
class StudentWorld;

class Actor : public GraphObject
{
public:
	Actor(int imageID, int startX, int startY, StudentWorld* ptr, int dir = 0, double size = 1.0);
	virtual void doSomething() = 0;
	bool isAlive() const { return alive_; }
	virtual bool canMoveHere() const { return true; }
	virtual bool canStepOnHere() const { return false; }
	virtual bool canClimbHere() const { return false; }
	virtual bool isEnemy() const { return false; }
	virtual bool canBeBurned() const { return false; }

	virtual void beAttacked();
	void setDead() { alive_ = false; }

protected:
	StudentWorld* getWorld() { return ptrToWorld_; }
	void getNewLocation(int& x, int& y, int dir);
	int reverseDirection(int direction);

	int getTick() const { return tick_; }
	void setTick(int x) { tick_ = x; }
	void incrementTick() { tick_++; }
private:
	StudentWorld* ptrToWorld_;
	bool alive_;
	int tick_;
};

class Player : public Actor
{
public:
	Player(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size = 1.0);
	virtual void doSomething();
	void continueJumping();
	void incrementBurps() { burps_ += 5; }
	int getBurps() const { return burps_; }
	void freeze();
	virtual void beAttacked();
private:
	int jumpTick_;
	int freezeTick_;
	int burps_;
};

class Floor : public Actor 
{
public:
	Floor(int imageID, int startX, int startY, StudentWorld* ptr, int dir = GraphObject::none, double size = 1.0);
	virtual void doSomething() {/*does nothing*/ }
	virtual bool canMoveHere() const { return false; }
	virtual bool canStepOnHere() const { return true; }
};

class Ladder : public Actor
{
public:
	Ladder(int imageID, int startX, int startY, StudentWorld* ptr, int dir = GraphObject::none, double size = 1.0);
	virtual void doSomething() {/*does nothing*/ }
	virtual bool canStepOnHere() const { return true; }
	virtual bool canClimbHere() const { return true; }
};

class Kong : public Actor
{
public:
	Kong(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size = 1.0);
	virtual void doSomething();
private:
	bool shouldFlee();

	bool flee_;
	int fleeTick_;
	int barrelFreq_;
};

class ExtraLifeGoodie : public Actor
{
public:
	ExtraLifeGoodie(int imageID, int startX, int startY, StudentWorld* ptr, int dir = GraphObject::none, double size = 1.0);
	virtual void doSomething();
};

class GarlicGoodie : public Actor
{
public:
	GarlicGoodie(int imageID, int startX, int startY, StudentWorld* ptr, int dir = GraphObject::none, double size = 1.0);
	virtual void doSomething();
};

class Bonfire : public Actor
{
public:
	Bonfire(int imageID, int startX, int startY, StudentWorld* ptr, int dir = GraphObject::none, double size = 1.0);
	virtual void doSomething();
};

class Koopa : public Actor
{
public:
	Koopa(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size = 1.0);
	virtual void doSomething();
	virtual bool isEnemy() const { return true; }
	virtual void beAttacked();
private:
	int coolDownTimer_;
};

class Burp : public Actor
{
public:
	Burp(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size = 1.0);
	virtual void doSomething();
};

class Fireball : public Actor
{
public:
	Fireball(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size = 1.0);
	virtual void doSomething();
	virtual bool isEnemy() const { return true; }
	virtual void beAttacked();

	static const int CLIMBING_UP = 1;
	static const int NOT_CLIMBING = 0;
	static const int CLIMBING_DOWN = -1;
private:
	bool chance1outof3();
	int state_;
};

class Barrel : public Actor
{
public:
	Barrel(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size = 1.0);
	virtual void doSomething();
	virtual bool canBeBurned() const { return true; }
	virtual bool isEnemy() const { return true; }
	virtual void beAttacked();
private:
	bool isFalling_;
};

#endif // ACTOR_H_