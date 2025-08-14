#ifndef STUDENTWORLD_H_
#define STUDENTWORLD_H_

#include "GameWorld.h"
#include "Level.h"
#include <vector>
#include <string>

// Students:  Add code to this file, StudentWorld.cpp, Actor.h, and Actor.cpp
class Actor;
class Player;

class StudentWorld : public GameWorld
{
public:
  StudentWorld(std::string assetPath);
  virtual int init();
  virtual int move();
  virtual void cleanUp();
  ~StudentWorld();
  
  Actor* getActorAt(int x, int y);
  Player* getPlayer() { return ptrToPlayer_; }
  bool canMoveTo(int x, int y);
  bool canStepOn(int x, int y);
  bool onLadder(int x, int y);
  bool onSameSquareAsPlayer(Actor* p);

  void createNewBurpAt(int x, int y, int dir);
  void createNewBarrelAt(int x, int y, int dir);
  void maybeCreateNewExtraLifeGoodie(int x, int y);
  void maybeCreateGarlicGoodie(int x, int y);

  void attackBarrel(int x, int y);
  void attackEnemy(int x, int y);

  void completeLevel() { levelCompleted_ = true; }
  static const int LEVEL_BONUS = 1000;

private:
	void updateDisplayText();
	void removeDeadGameObject();
	void generateLevelString(std::string& s);
	int randomDirection();

	std::vector<Actor*> actors_;
	Player* ptrToPlayer_;
	bool levelCompleted_;
};

#endif // STUDENTWORLD_H_
