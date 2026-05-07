#include "StudentWorld.h"
#include "GameConstants.h"
#include <string>
#include <sstream>
#include <iomanip>  
using namespace std;

GameWorld* createStudentWorld(string assetPath)
{
    return new StudentWorld(assetPath);
}

// Students:  Add code to this file, StudentWorld.h, Actor.h, and Actor.cpp
// Do not change or remove the createStudentWorld implementation above.

StudentWorld::StudentWorld(string assetPath)
: GameWorld(assetPath)
{
	m_player = nullptr;
    m_timer = 0;
	m_lemsSaved = 0;
	m_lemsDead = 0;
	m_lemsSpawned = 0;
}

StudentWorld::~StudentWorld()
{
    cleanUp();
}

int StudentWorld::init()
{
	std::string fileName = buildFileName();
	Level lev(assetPath());
	Level::LoadResult result = lev.loadLevel(fileName);
    if (result == Level::load_fail_file_not_found)
        return GWSTATUS_PLAYER_WON;
    else if (result == Level::load_fail_bad_format)
		return GWSTATUS_LEVEL_ERROR;
    m_timer = STARTING_TICKS;
	m_lemsSaved = 0;
	m_lemsDead = 0;
	m_lemsSpawned = 0;
    for (int x = 0; x < VIEW_WIDTH; x++) {
        for (int y = 0; y < VIEW_HEIGHT; y++) {
			Coord temp(x, y);
            Level::MazeEntry item = lev.getContentsOf(temp);
			createActor(temp, item);
        }
    }
    std::string tools = lev.getTools();
	m_player = new Player(this, tools);
    return GWSTATUS_CONTINUE_GAME;
}

int StudentWorld::move()
{
	m_timer--;
	m_player->doSomething();
    for (int i = 0; i < m_actors.size(); i++) {
		if (m_actors[i]->isActive() == true)
		    m_actors[i]->doSomething();
    }
	removeActor();
    updateDisplay();
    if (m_lemsDead >= DEATHS) {
        decLives();
		return GWSTATUS_PLAYER_DIED;
    }
    if (m_timer <= 0) {
        if (m_lemsSaved < SAVES) {
            decLives();
            return GWSTATUS_PLAYER_DIED;
        }
    }
    if ((m_timer <= 0 || m_lemsSpawned == m_lemsDead + m_lemsSaved) && (m_lemsSaved >= SAVES && maxLemmings())) {
        increaseScore(m_timer);
        playSound(SOUND_FINISHED_LEVEL);
        return GWSTATUS_FINISHED_LEVEL;
    }
    return GWSTATUS_CONTINUE_GAME;
}

void StudentWorld::cleanUp()
{
    for (int i = 0; i < m_actors.size(); i++) {
        delete m_actors[i];
    }
	m_actors.clear();
	delete m_player;
	m_player = nullptr;
}

std::string StudentWorld::buildFileName() const {
    string levelStr = to_string(getLevel());
    if (getLevel() < 10)
        levelStr = "0" + levelStr;
    return "level" + levelStr + ".txt";
}

void StudentWorld::createActor(Coord temp, Level::MazeEntry item) {
    switch (item) {
        case Level::floor:
            m_actors.push_back(new FloorBrick(temp, this));
            break;
        case Level::lemming_factory:
            m_actors.push_back(new LemmingFactory(temp, this));
            break;
        case Level::ice_monster:
            m_actors.push_back(new IceMonster(temp, this));
            break;
        case Level::bonfire:
            m_actors.push_back(new Bonfire(temp, this));
            break;
        case Level::trampoline:
            m_actors.push_back(new Trampoline(temp, this));
            break;
        case Level::net:
            m_actors.push_back(new Net(temp, this));
            break;
        case Level::left_one_way_door:
            m_actors.push_back(new OneWayDoor(temp, this, GraphObject::left));
            break;
        case Level::right_one_way_door:
            m_actors.push_back(new OneWayDoor(temp, this, GraphObject::right));
            break;
        case Level::pheromone:
            m_actors.push_back(new Pheromone(temp, this));
            break;
        case Level::spring:
            m_actors.push_back(new Spring(temp, this));
            break;
        case Level::lemming_exit:
            m_actors.push_back(new Exit(temp, this));
            break;
        default:
            break;
    }
}

void StudentWorld::updateDisplay() {
    std::ostringstream oss;

    oss << "Score: " << std::setw(5) << std::setfill('0') << getScore()
        << "  Level: " << std::setw(2) << std::setfill('0') << getLevel()
        << "  Lives: " << std::setw(2) << std::setfill('0') << getLives()
		<< "  Saved: " << std::setw(2) << std::setfill('0') << m_lemsSaved
        << "  Tools: " << getToolsDisplay()
        << "  Time left: " << std::setw(4) << std::setfill('0') << m_timer;

    setGameStatText(oss.str());
}

std::string StudentWorld::getToolsDisplay() const {
    std::string inventory = m_player->getInventory();
    if (inventory == "")
        return "None";
    return inventory;
}

void StudentWorld::removeActor() {
    for (int i = 0; i < m_actors.size(); i++) {
        if (m_actors[i]->isActive() == false) {
            delete m_actors[i];
            m_actors.erase(m_actors.begin() + i);
            i--;
        }
    }
}

bool StudentWorld::isBlocked(Coord coord) const {
    for (int i = 0; i < m_actors.size(); i++) {
        Coord actorCoord = m_actors[i]->getCoord();
        if (actorCoord.x == coord.x && actorCoord.y == coord.y && m_actors[i]->isSolid() == true)
            return true;
    }
    return false;
}

bool StudentWorld::isEmpty(Coord coord) const {
    for (int i = 0; i < m_actors.size(); i++) {
        Coord actorCoord = m_actors[i]->getCoord();
        if (actorCoord.x == coord.x && actorCoord.y == coord.y && m_actors[i]->isActive() == true)
            return false;
    }
    return true;
}

bool StudentWorld::killLemmingAt(Coord coord) {
	bool success = false;
    for (int i = 0; i < m_actors.size(); i++) {
        Coord actorCoord = m_actors[i]->getCoord();
        if (actorCoord.x == coord.x && actorCoord.y == coord.y && m_actors[i]->isKillable() == true) {
            playSound(SOUND_LEMMING_DIE);
            recordDeath();
            m_actors[i]->deactivate();
			success = true;
        }
    }
	return success;
}

void StudentWorld::saveLemmingAt(Coord coord) {
    for (int i = 0; i < m_actors.size(); i++) {
        Coord actorCoord = m_actors[i]->getCoord();
        if (actorCoord.x == coord.x && actorCoord.y == coord.y && m_actors[i]->isSaveable() == true) {
            playSound(SOUND_LEMMING_SAVED);
            recordSave();
            increaseScore(100);
            m_actors[i]->deactivate();
            return;
        }
    }
}

void StudentWorld::redirectActorAt(Coord coord, int dir) {
    for (int i = 0; i < m_actors.size(); i++) {
        Coord actorCoord = m_actors[i]->getCoord();
        if (actorCoord.x == coord.x && actorCoord.y == coord.y && m_actors[i]->isRedirectable() == true) {
            m_actors[i]->setDirection(dir);
        }
    }
}

Actor* StudentWorld::checkClimb(Coord coord) const {
    for (int i = 0; i < m_actors.size(); i++) {
        Coord actorCoord = m_actors[i]->getCoord();
        if (actorCoord.x == coord.x && actorCoord.y == coord.y && m_actors[i]->isClimbable() == true) {
            return m_actors[i];
        }
    }
    return nullptr;
}

Actor* StudentWorld::checkBounce(Coord coord) const {
    for (int i = 0; i < m_actors.size(); i++) {
        Coord actorCoord = m_actors[i]->getCoord();
        if (actorCoord.x == coord.x && actorCoord.y == coord.y && m_actors[i]->isBouncable() == true) {
            return m_actors[i];
        }
    }
    return nullptr;
}

bool StudentWorld::findAttractor(Coord coord, int& dir) const {
    int closestDistance = 6;
    bool found = false;
    for (int i = 0; i < m_actors.size(); i++) {
        if (!m_actors[i]->isAttractive() || !m_actors[i]->isActive())
            continue;
        if (m_actors[i]->getCoord().y != coord.y)
            continue;
        int dx = m_actors[i]->getCoord().x - coord.x;
        if (dx == 0)
            continue;
        int dist = abs(dx);
        if (dist > 5)
            continue;
        if (dist < closestDistance) {
            closestDistance = dist;
            if (dx < 0)
                dir = GraphObject::left;
            else
				dir = GraphObject::right;
            found = true;
        }
    }
    return found;
}