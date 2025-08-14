#include "StudentWorld.h"
#include "GameConstants.h"
#include "GraphObject.h"
#include "Level.h"
#include "Actor.h"
#include <string>
#include <sstream>
#include <iomanip> 
using namespace std;

GameWorld* createStudentWorld(string assetPath)
{
    return new StudentWorld(assetPath);
}

// Students:  Add code to this file, StudentWorld.h, Actor.h, and Actor.cpp

StudentWorld::StudentWorld(string assetPath)
: GameWorld(assetPath)
{
    ptrToPlayer_ = nullptr;
    levelCompleted_ = false;
}

int StudentWorld::init()
{
    Level lev(assetPath());

    string level = "level00.txt";
    generateLevelString(level);
    Level::LoadResult result = lev.loadLevel(level);

    //if no level data file with the number, or if the level just completed is level 99
    //return GWSTATUS_PLAYER_WON
    if (result == Level::load_fail_file_not_found || getLevel() == 99)
        return GWSTATUS_PLAYER_WON;

    if (result == Level::load_fail_bad_format)
        return GWSTATUS_LEVEL_ERROR;

    levelCompleted_ = false;

    for (int x{}; x < VIEW_WIDTH; ++x) {
        for (int y{}; y < VIEW_HEIGHT; ++y) 
        {
            Level::MazeEntry item = lev.getContentsOf(x, y);

            if (item == Level::player){
                Player* playerPtr = new Player(IID_PLAYER, x, y, this, GraphObject::right);
                ptrToPlayer_ = playerPtr;
            }
            else if (item == Level::floor) {
                Floor* floorPtr = new Floor(IID_FLOOR, x, y, this);
                actors_.push_back(floorPtr);
            }
            else if (item == Level::ladder) {
                Ladder* ladderPtr = new Ladder(IID_LADDER, x, y, this);
                actors_.push_back(ladderPtr);
            }
            else if (item == Level::left_kong) {
                Kong* kongPtr = new Kong(IID_KONG, x, y, this, GraphObject::left);
                actors_.push_back(kongPtr);
            }
            else if (item == Level::right_kong) {
                Kong* kongPtr = new Kong(IID_KONG, x, y, this, GraphObject::right);
                actors_.push_back(kongPtr);
            }
            else if (item == Level::extra_life) {
                ExtraLifeGoodie* extralifePtr = new ExtraLifeGoodie(IID_EXTRA_LIFE_GOODIE, x, y, this);
                actors_.push_back(extralifePtr);
            }
            else if (item == Level::garlic) {
                GarlicGoodie* garlicPtr = new GarlicGoodie(IID_GARLIC_GOODIE, x, y, this);
                actors_.push_back(garlicPtr);
            }
            else if (item == Level::bonfire) {
                Bonfire* bonfirePtr = new Bonfire(IID_BONFIRE, x, y, this);
                actors_.push_back(bonfirePtr);
            }
            else if (item == Level::koopa) {
                Koopa* koopaPtr = new Koopa(IID_KOOPA, x, y, this, randomDirection());
                actors_.push_back(koopaPtr);
            }
            else if (item == Level::fireball) {
                Fireball* fireballPtr = new Fireball(IID_FIREBALL, x, y, this, randomDirection());
                actors_.push_back(fireballPtr);
            }
        }
    }

    return GWSTATUS_CONTINUE_GAME;
}

int StudentWorld::move()
{
    updateDisplayText();

    //ask player to do something
    ptrToPlayer_->doSomething();

    //ask other actors to do something
    for (std::size_t i = 0; i < actors_.size(); ++i){
        if (actors_[i]->isAlive())
        {
            actors_[i]->doSomething();
        }
    }

    removeDeadGameObject();

    if (ptrToPlayer_->isAlive() == false)
        return GWSTATUS_PLAYER_DIED;

    if (levelCompleted_) {
        increaseScore(1000);
        return GWSTATUS_FINISHED_LEVEL;
    }
    
    return GWSTATUS_CONTINUE_GAME;
}

void StudentWorld::cleanUp()
{
    //std::cout << "level " << getLevel() << " cleanUp() called\n";
    auto it = actors_.begin();
    while (it != actors_.end()) {
        delete (*it);
        it = actors_.erase(it);
    }
    
    delete ptrToPlayer_;
    ptrToPlayer_ = nullptr;
}

StudentWorld::~StudentWorld()
{
    cleanUp();
}

void StudentWorld::generateLevelString(std::string& s)
{
    int currLevel = getLevel();
    const int FIRST_DIGIT = 5;
    const int SECOND_DIGIT = 6;
    if (currLevel < 10) {
        s[SECOND_DIGIT] = '0' + currLevel;
    }
    else {
        s[FIRST_DIGIT] = '0' + (currLevel / 10);
        s[SECOND_DIGIT] = '0' + (currLevel % 10);
    }
}
void StudentWorld::updateDisplayText()
{
    int score = getScore();
    int level = getLevel();
    int livesLeft = getLives();
    int burps = ptrToPlayer_->getBurps();

    ostringstream oss;
    oss.fill('0');
    oss << "Score: " << setw(7) << score;
    oss << "  Level: " << setw(2) << level;
    oss << "  Lives: " << setw(2) << livesLeft;
    oss << "  Burps: " << setw(2) << burps;
    string s = oss.str();
    
    setGameStatText(s);
}
void StudentWorld::removeDeadGameObject()
{
    auto it = actors_.begin();
    while (it != actors_.end())
    {
        if ((*it)->isAlive() == false) {
            delete (*it);
            it = actors_.erase(it);
        }
        else
            it++;
    }
}
bool StudentWorld::canMoveTo(int x, int y)
{
    Actor* ptr = getActorAt(x, y);
    if (ptr == nullptr || ptr->canMoveHere())
        return true;
    return false;
}
bool StudentWorld::canStepOn(int x, int y)
{
    Actor* ptr = getActorAt(x, y);
    if (ptr != nullptr && ptr->canStepOnHere())
        return true;
    return false;
}
Actor* StudentWorld::getActorAt(int x, int y)
{
    for (std::size_t i = 0; i < actors_.size(); ++i)
    {
        if (actors_[i]->getX() == x && actors_[i]->getY() == y)
            return actors_[i];
    }

    //not found, then (x, y) is empty
    return nullptr;
}
bool StudentWorld::onLadder(int x, int y)
{
    for (std::size_t i = 0; i < actors_.size(); ++i)
    {
        if (actors_[i]->getX() == x && actors_[i]->getY() == y && actors_[i]->canClimbHere())
            return true;
    }
    return false;
}

bool StudentWorld::onSameSquareAsPlayer(Actor* p)
{
    if (ptrToPlayer_->getX() == p->getX() && ptrToPlayer_->getY() == p->getY())
        return true;
    return false;
}

void StudentWorld::createNewBurpAt(int x, int y, int dir)
{
    Burp* burpPtr = new Burp(IID_BURP, x, y, this, dir);
    actors_.push_back(burpPtr);
}

void StudentWorld::createNewBarrelAt(int x, int y, int dir)
{
    Barrel* barrelPtr = new Barrel(IID_BARREL, x, y, this, dir);
    actors_.push_back(barrelPtr);
}

void StudentWorld::maybeCreateNewExtraLifeGoodie(int x, int y)
{
    int n = randInt(1, 3);
    if (n == 1)
    {
        ExtraLifeGoodie* ptr = new ExtraLifeGoodie(IID_EXTRA_LIFE_GOODIE, x, y, this);
        actors_.push_back(ptr);
    }
}
void StudentWorld::maybeCreateGarlicGoodie(int x, int y)
{
    int n = randInt(1, 3);
    if (n == 1)
    {
        GarlicGoodie* ptr = new GarlicGoodie(IID_GARLIC_GOODIE, x, y, this);
        actors_.push_back(ptr);
    }
}

int StudentWorld::randomDirection()
{
    int r = randInt(0, 1);
    if (r == 0)
        return GraphObject::left;

    return GraphObject::right;
}

void StudentWorld::attackBarrel(int x, int y)
{
    for (std::size_t i = 0; i < actors_.size(); ++i)
    {
        if (actors_[i]->getX() == x && actors_[i]->getY() == y && actors_[i]->canBeBurned()) {
            actors_[i]->beAttacked();
            return;
        }
    }
}

void StudentWorld::attackEnemy(int x, int y)
{
    for (std::size_t i = 0; i < actors_.size(); ++i)
    {
        if (actors_[i]->getX() == x && actors_[i]->getY() == y && actors_[i]->isEnemy()) {
            actors_[i]->beAttacked();
        }
    }
}