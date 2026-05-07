#include "Actor.h"
#include "StudentWorld.h"

void Actor::turnAround() {
	if (getDirection() == right)
		setDirection(left);
	else
		setDirection(right);
}

void LemmingFactory::doSomething()
{
	m_timer++;
	if (m_timer >= SPAWN_INTERVAL) {
		if (!getWorld()->maxLemmings()) {
			getWorld()->addActor(new Lemming(getCoord(), getWorld()));
			getWorld()->recordLemming();
		}
		m_timer = 0;
	}
}

void Exit::doSomething() {
	getWorld()->saveLemmingAt(getCoord());
}

void Player::doSomething() {
	int ch;
	if (getWorld()->getKey(ch)) {
		switch (ch) {
			case KEY_PRESS_LEFT:
				if (getCoord().x > 1)
					moveTo(left);
				break;
			case KEY_PRESS_RIGHT:
				if (getCoord().x < VIEW_WIDTH - 2)
					moveTo(right);
				break;
			case KEY_PRESS_DOWN:
				if (getCoord().y > 1)
					moveTo(down);
				break;
			case KEY_PRESS_UP:
				if (getCoord().y < VIEW_HEIGHT - 2)
					moveTo(up);
				break;
			case 'T':
			case 't':
				attemptTool('T');
				break;
			case 'N':
			case 'n':
				attemptTool('N');
				break;
			case 'P':
			case 'p':
				attemptTool('P');
				break;
			case 'S':
			case 's':
				attemptTool('S');
				break;
			case '<':
				attemptTool('<');
				break;
			case '>':
				attemptTool('>');
				break;
			default:
				break;
		}
	}
}

void Player::attemptTool(int key) {
	if (!hasTool(key))
		return;
	if (!getWorld()->isEmpty(getCoord()))
		return;
	switch (key) {
		case 'T':
		case 't':
			getWorld()->addActor(new Trampoline(getCoord(), getWorld()));
			break;
		case 'N':
		case 'n':
			getWorld()->addActor(new Net(getCoord(), getWorld()));
			break;
		case 'P':
		case 'p':
			getWorld()->addActor(new Pheromone(getCoord(), getWorld()));
			break;
		case 'S':
		case 's':
			getWorld()->addActor(new Spring(getCoord(), getWorld()));
			break;
		case '<':
			getWorld()->addActor(new OneWayDoor(getCoord(), getWorld(), left));
			break;
		case '>':
			getWorld()->addActor(new OneWayDoor(getCoord(), getWorld(), right));
			break;
		default:
			break;
	}
	consumeTool(key);
}

void Player::consumeTool(char tool) {
	size_t pos = m_inventory.find(tool);
	if (pos != std::string::npos)
		m_inventory.erase(pos, 1);
}

void Lemming::doSomething() {
	if (!isActive())
		return;
	if (!shouldAct())
		return;
	attract();
	switch (m_state) {
		case WALKING:
			walk();
			break;
		case FALLING:
			fall();
			break;
		case CLIMBING:
			climb();
			break;
		case BOUNCING:
			bounce();
			break;
		default:
			return;
	}
}

bool Lemming::shouldAct() {
	m_timer++;
	int interval;
	if (m_state == WALKING)
		interval = WALK_INTERVAL;
	else
		interval = GEN_INTERVAL;
	if (m_timer >= interval) {
		m_timer = 0;
		return true;
	}
	return false;
}

void Lemming::launch(int height) {
	if (m_state == BOUNCING)
		return;
	m_state = BOUNCING;
	m_stepsLeft = height;
	m_timer = 0;
}

void Lemming::walk() {
	if (getWorld()->checkClimb(getCoord()) != nullptr) {
		m_state = CLIMBING;
		return;
	}
	int dir = getDirection();
	Coord nextCoord = getTargetCoord(dir);
	Coord nextFloor = getTargetCoord(nextCoord, down);
	if (getWorld()->isBlocked(nextCoord)) {
		turnAround();
		return;
	}
	if (getWorld()->isBlocked(nextFloor)) {
		moveTo(nextCoord);
		return;
	}
	m_state = FALLING;
	m_fallDistance = 0;
	moveTo(nextCoord);
}

void Lemming::fall() {
	if (getWorld()->checkClimb(getCoord()) != nullptr) {
		m_state = CLIMBING;
		return;
	}
	Coord nextFloor = getTargetCoord(down);
	if (getWorld()->isBlocked(nextFloor)) {
		if (m_fallDistance > MAX_FALL_DISTANCE)
			getWorld()->killLemmingAt(getCoord());
		else {
			m_state = WALKING;
			m_fallDistance = 0;
		}
		return;
	}
	m_fallDistance++;
	moveTo(nextFloor);
}

void Lemming::climb() {
	if (!getWorld()->checkClimb(getCoord())) {
		m_state = WALKING;
		return;
	}
	Coord nextClimb = getTargetCoord(up);
	if (getWorld()->isBlocked(nextClimb))
		return;
	moveTo(nextClimb);
}

void Lemming::bounce() {
	if (getWorld()->checkClimb(getCoord()) != nullptr) {
		m_state = CLIMBING;
		return;
	}
	if (m_stepsLeft > 0) {
		Coord nextBounce = getTargetCoord(up);
		if (!getWorld()->isBlocked(nextBounce)) {
			moveTo(nextBounce);
			m_stepsLeft--;
		}
		else
			m_stepsLeft = 0;
		if (m_stepsLeft > 0)
			return;
	}
	Coord nextCoord = getTargetCoord(getDirection());
	if (!getWorld()->isBlocked(nextCoord))
		moveTo(nextCoord);
	else
		turnAround();
	m_state = FALLING;
	m_fallDistance = 0;
}

void Lemming::attract() {
	int dir;
	if (getWorld()->findAttractor(getCoord(), dir))
		setDirection(dir);
}

bool Hazard::killLemming()
{
	return getWorld()->killLemmingAt(getCoord());
}

void Bonfire::doSomething()
{
	killLemming();
}

bool IceMonster::shouldAct() {
	m_timer++;
	if (m_timer >= MOVE_INTERVAL) {
		m_timer = 0;
		return true;
	}
	return false;
}

void IceMonster::doSomething()
{
	if (killLemming())
		return;
	if (!shouldAct())
		return;
	int dir = getDirection();
	Coord nextCoord = getTargetCoord(dir);
	Coord nextFloor = getTargetCoord(nextCoord, down);
	if (!(getWorld()->isBlocked(nextFloor)) || getWorld()->isBlocked(nextCoord))
		turnAround();
	else
		moveTo(nextCoord);
}

void Launcher::doSomething() {
	Actor* actor = getWorld()->checkBounce(getCoord());
	if (actor == nullptr)
		return;
	actor->launch(getBounceHeight(actor));
	getWorld()->playSound(SOUND_BOUNCE);
}

int Trampoline::getBounceHeight(Actor* actor) const {
	int height = actor->getFallDistance() - 1;
	if (height <= 0)
		return 0;
	return height;
}

void OneWayDoor::doSomething()
{
	getWorld()->redirectActorAt(getCoord(), getDirection());
}