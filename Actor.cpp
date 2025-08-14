#include "Actor.h"
#include "StudentWorld.h"


// Students:  Add code to this file, Actor.h, StudentWorld.h, and StudentWorld.cpp
Actor::Actor(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:GraphObject(imageID, startX, startY, dir, size)
{
	ptrToWorld_ = ptr;
	alive_ = true;
	tick_ = 0;
}
void Actor::getNewLocation(int& x, int& y, int dir)
{
	switch (dir)
	{
	case up: y++; break;
	case down: y--; break;
	case left: x--; break;
	case right: x++; break;
	default:	break;
	}
}
int Actor::reverseDirection(int direction)
{
	if (direction == left)
		return right;
	else
		return left;
}
void Actor::beAttacked()
{
	alive_ = false;
}
Player::Player(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
	jumpTick_ = 0;
	freezeTick_ = 0;
	burps_ = 0;
}

void Player::doSomething()
{
	if (!isAlive())
		return;

	int currX = getX();
	int currY = getY();

	//if player is in process of jumping, continue next step of jumping and return
	if (jumpTick_ != 0) {
		continueJumping();
		return;
	}

	//if player is frozen
	//decrement the freeze timer and return
	if (freezeTick_ > 0) {
		--freezeTick_;
		return;
	}

	//check if the player is standing on top of floor/ladder, or climbing on a ladder
	// if not, fall
	if (getWorld()->canStepOn(currX, currY - 1) == false 
		&& getWorld()->onLadder(currX, currY) == false)
	{
		moveTo(currX, currY - 1);
		return;
	}

	int ch{};
	if (getWorld()->getKey(ch))
	{
		if (ch == KEY_PRESS_LEFT) {
			if (getDirection() == right)
				setDirection(left);
			else {
				if (getWorld()->canMoveTo(currX - 1, currY))
					moveTo(currX - 1, currY);
			}
		}
		else if (ch == KEY_PRESS_RIGHT) {
			if (getDirection() == left)
				setDirection(right);
			else {
				if (getWorld()->canMoveTo(currX + 1, currY))
					moveTo(currX + 1, currY);
			}
		}
		else if (ch == KEY_PRESS_UP)
		{
			if (getWorld()->onLadder(currX, currY) && getWorld()->canMoveTo(currX, currY + 1))
				moveTo(currX, currY + 1);
		}
		else if (ch == KEY_PRESS_DOWN)
		{
			if (getWorld()->onLadder(currX, currY - 1) && getWorld()->canMoveTo(currX, currY - 1))
				moveTo(currX, currY - 1);
		}
		else if (ch == KEY_PRESS_SPACE)
		{
			getWorld()->playSound(SOUND_JUMP);
			continueJumping();
		}
		else if (ch == KEY_PRESS_TAB)
		{
			if (burps_ > 0) {
				getWorld()->playSound(SOUND_BURP);
				getNewLocation(currX, currY, getDirection());
				getWorld()->createNewBurpAt(currX, currY, getDirection());
				--burps_;
			}
		}
	}
}
void Player::continueJumping()
{
	//compute the new target x,y location for the next step of the jump sequence
	int newX = getX();
	int newY = getY();
	switch (jumpTick_)
	{
	case 0:		
		getNewLocation(newX, newY, up);					break;
	case 1:
	case 2:
	case 3:
		getNewLocation(newX, newY, getDirection());		break;
	case 4:
		getNewLocation(newX, newY, down);				break;
	default: break;
	}

	//check if the new location is free from obstruction
	if (getWorld()->canMoveTo(newX, newY) == false || newX >= VIEW_WIDTH || newY >= VIEW_HEIGHT) {
		jumpTick_ = 0;
		return;
	}
	else {
		moveTo(newX, newY);
		if (getWorld()->onLadder(newX, newY)) {
			jumpTick_ = 0;
			return;
		}
	}
	
	//if the player is already on the last step of jumping
	if (jumpTick_ >= 4) {
		jumpTick_ = 0;
		return;
	}

	++jumpTick_;
}
void Player::freeze()
{
	freezeTick_ = 50;
}
void Player::beAttacked()
{
	setDead();
	getWorld()->decLives();
}

Floor::Floor(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
}

Ladder::Ladder(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
}

Kong::Kong(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
	flee_ = false;
	fleeTick_ = 0;
	barrelFreq_ = std::max((200 - 50 * ptr->getLevel()), 50);
}

void Kong::doSomething()
{
	if (!isAlive())
		return;

	increaseAnimationNumber();

	if (shouldFlee())
		flee_ = true;

	//throw barrels
	if (getTick() == barrelFreq_ && !flee_)
	{
		int currX = getX();
		int currY = getY();
		getNewLocation(currX, currY, getDirection());
		getWorld()->createNewBarrelAt(currX, currY, getDirection());
		setTick(0);
	}

	if (fleeTick_ == 4)
	{
		fleeTick_ = 0;
		if (flee_) {
			int newX = getX();
			int newY = getY() + 1;
			if (newY >= VIEW_HEIGHT)
			{
				getWorld()->playSound(SOUND_FINISHED_LEVEL);
				getWorld()->completeLevel();
			}
			else {
				moveTo(newX, newY);
			}
		}
		return;
	}
	++fleeTick_;
	incrementTick();
}

bool Kong::shouldFlee()
{
	int playerX = getWorld()->getPlayer()->getX();
	int playerY = getWorld()->getPlayer()->getY();

	int xDif = getX() - playerX;
	int yDif = getY() - playerY;

	if (xDif * xDif + yDif * yDif <= 4)
		return true;
	
	return false;
}

ExtraLifeGoodie::ExtraLifeGoodie(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
}

void ExtraLifeGoodie::doSomething()
{
	if (!isAlive())
		return;
	
	//if it's on the same square as player
	if (getWorld()->onSameSquareAsPlayer(this))
	{
		getWorld()->increaseScore(50);
		setDead();
		getWorld()->playSound(SOUND_GOT_GOODIE);
		getWorld()->incLives();
	}

}

GarlicGoodie::GarlicGoodie(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
}

void GarlicGoodie::doSomething()
{
	if (!isAlive())
		return;

	//if it's on the same square as player
	if (getWorld()->onSameSquareAsPlayer(this))
	{
		getWorld()->increaseScore(25);
		setDead();
		getWorld()->playSound(SOUND_GOT_GOODIE);
		getWorld()->getPlayer()->incrementBurps();
	}
}

Bonfire::Bonfire(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
}
void Bonfire::doSomething()
{
	if (!isAlive())
		return;

	increaseAnimationNumber();

	//if it's on the same square as player
	if (getWorld()->onSameSquareAsPlayer(this))
	{
		getWorld()->getPlayer()->beAttacked();
	}

	//if it's on the same square as a barrel
	//attack the barrel
	getWorld()->attackBarrel(getX(), getY());
}

Koopa::Koopa(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
	coolDownTimer_ = 0;
}
void Koopa::doSomething()
{
	if (!isAlive())
		return;

	if (getWorld()->onSameSquareAsPlayer(this) && coolDownTimer_ == 0)
	{
		getWorld()->getPlayer()->freeze();
		coolDownTimer_ = 50;
		return;
	}

	if (coolDownTimer_ > 0)
		--coolDownTimer_;

	//once every 10 calls, attempt to move
	if (getTick() == 0)
	{
		int newX = getX();
		int newY = getY();
		getNewLocation(newX, newY, getDirection());

		if (getWorld()->canStepOn(newX, newY - 1) && getWorld()->canMoveTo(newX, newY))
			moveTo(newX, newY);
		else {
			int newDir = reverseDirection(getDirection());
			setDirection(newDir);
		}
	}

	if (getTick() >= 9)
		setTick(0);
	else
		incrementTick();
}
void Koopa::beAttacked()
{
	setDead();
	
	getWorld()->playSound(SOUND_ENEMY_DIE);
	getWorld()->increaseScore(100);

	getWorld()->maybeCreateNewExtraLifeGoodie(getX(), getY());
}

Burp::Burp(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
}
void Burp::doSomething()
{
	if (!isAlive())
		return;

	if (getTick() >= 5) {
		setDead();
		return;
	}

	getWorld()->attackEnemy(getX(), getY());

	incrementTick();
}

Fireball::Fireball(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
	state_ = NOT_CLIMBING;
}
void Fireball::doSomething()
{
	if (!isAlive())
		return;

	if (getWorld()->onSameSquareAsPlayer(this)) {
		getWorld()->getPlayer()->beAttacked();
		return;
	}
	
	if (getTick() == 10)
	{
		int x = getX();
		int y = getY();
		bool movedUpOrDown = false;

		if (getWorld()->onLadder(x, y) && getWorld()->canMoveTo(x, y + 1)
			&& state_ != CLIMBING_DOWN) {
			if (state_ == CLIMBING_UP || chance1outof3())
			{
				state_ = CLIMBING_UP;
				moveTo(x, y + 1);
				movedUpOrDown = true;
			}
		}
		else if (getWorld()->onLadder(x, y - 1) && state_ != CLIMBING_UP)
		{
			if (state_ == CLIMBING_DOWN || chance1outof3())
			{
				state_ = CLIMBING_DOWN;
				moveTo(x, y - 1);
				movedUpOrDown = true;
			}
		}

		if (!movedUpOrDown)
		{
			if (state_ == CLIMBING_UP &&
				(getWorld()->canMoveTo(x, y + 1) == false || getWorld()->onLadder(x, y + 1) == false))
				state_ = NOT_CLIMBING;
			else if (state_ = CLIMBING_DOWN &&
				(getWorld()->canMoveTo(x, y - 1) == false || getWorld()->onLadder(x, y - 1) == false))
				state_ = NOT_CLIMBING;

			//try to move horizontally
			int newX = x;
			int newY = y;
			getNewLocation(newX, newY, getDirection());

			if (getWorld()->canStepOn(newX, newY - 1) && getWorld()->canMoveTo(newX, newY))
				moveTo(newX, newY);
			else {
				int newDir = reverseDirection(getDirection());
				setDirection(newDir);
			}
		}

		if (getWorld()->onSameSquareAsPlayer(this)) {
			getWorld()->getPlayer()->beAttacked();
			return;
		}

		setTick(0);
	}

	incrementTick();
}
bool Fireball::chance1outof3()
{
	int r = randInt(1, 3);
	if (r == 1)
		return true;
	
	return false;
}
void Fireball::beAttacked()
{
	setDead();

	getWorld()->playSound(SOUND_ENEMY_DIE);
	getWorld()->increaseScore(100);

	getWorld()->maybeCreateGarlicGoodie(getX(), getY());
}

Barrel::Barrel(int imageID, int startX, int startY, StudentWorld* ptr, int dir, double size)
	:Actor(imageID, startX, startY, ptr, dir, size)
{
	isFalling_ = false;
}

void Barrel::doSomething()
{
	if (!isAlive())
		return;

	if (getWorld()->onSameSquareAsPlayer(this)) {
		getWorld()->getPlayer()->beAttacked();
		return;
	}

	//bonfire handled attacking barrels
	incrementTick();
	if (getWorld()->canMoveTo(getX(), getY() - 1)) {
		moveTo(getX(), getY() - 1);
		if (!isFalling_)
		{
			int newDir = reverseDirection(getDirection());
			setDirection(newDir);
			isFalling_ = true;
		}
		return;
	}
	isFalling_ = false;

	if (getTick() == 10)
	{
		setTick(0);

		//try to move horizontally
		int newX = getX();
		int newY = getY();
		getNewLocation(newX, newY, getDirection());

		if (getWorld()->canMoveTo(newX, newY))
			moveTo(newX, newY);
		else {
			int newDir = reverseDirection(getDirection());
			setDirection(newDir);
		}
		
		if (getWorld()->onSameSquareAsPlayer(this)) {
			getWorld()->getPlayer()->beAttacked();
			return;
		}
	}
}
void Barrel::beAttacked()
{
	setDead();
	getWorld()->playSound(SOUND_ENEMY_DIE);
	getWorld()->increaseScore(100);
}