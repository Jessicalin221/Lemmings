#ifndef ACTOR_H_
#define ACTOR_H_

#include "GraphObject.h"
#include <string>
class StudentWorld;

class Actor : public GraphObject
{
	public:
		Actor(int imageID, Coord startCoord, int dir, StudentWorld* world) : GraphObject(imageID, startCoord, dir), m_world(world), m_isActive(true) {}
		virtual ~Actor() {}
		virtual void doSomething() = 0;
		StudentWorld* getWorld() const { return m_world; }
		virtual void deactivate() { m_isActive = false; }
		virtual void turnAround();
		virtual bool isActive() const { return m_isActive; }
		virtual bool isSolid() const { return false; }
		virtual bool isAttractive() const { return false; }
		virtual bool isClimbable() const { return false; }
		virtual bool isRedirectable() const { return false; }
		virtual bool isBouncable() const { return false; }
		virtual bool isKillable() const { return false; }
		virtual bool isSaveable() const { return false; }
		virtual void launch(int height) {}
		virtual int getFallDistance() const { return 0; }
	private:
		StudentWorld* m_world;
		bool m_isActive;
};

class FloorBrick : public Actor
{
	public:
		FloorBrick(Coord startCoord, StudentWorld* world) : Actor(IID_FLOOR, startCoord, right, world) {}
		virtual ~FloorBrick() {}
		virtual void doSomething() {}
		virtual bool isSolid() const { return true; }
};

class LemmingFactory : public Actor
{
	public:
		LemmingFactory(Coord startCoord, StudentWorld* world) : Actor(IID_LEMMING_FACTORY, startCoord, right, world), m_timer(0) {}
		virtual ~LemmingFactory() {}
		virtual void doSomething();
	private:
		static const int SPAWN_INTERVAL = 100;
		int m_timer;
};

class Exit : public Actor
{
	public:
		Exit(Coord startCoord, StudentWorld* world) : Actor(IID_EXIT, startCoord, right, world) {}
		virtual ~Exit() {}
		virtual void doSomething();
};

class Player : public Actor
{
public:
	Player(StudentWorld* world, std::string tools) : Actor(IID_PLAYER, Coord(VIEW_WIDTH / 2, VIEW_HEIGHT / 2), right, world), m_inventory(tools) {}
	virtual ~Player() {}
	virtual void doSomething();
	std::string getInventory() const { return m_inventory; }
private:
	void attemptTool(int key);
	bool hasTool(char tool) const { return m_inventory.find(tool) != std::string::npos; }
	void consumeTool(char tool);
	std::string m_inventory;
};

class Lemming : public Actor
{
	public:
		Lemming(Coord startCoord, StudentWorld* world) : Actor(IID_LEMMING, startCoord, right, world), m_state(WALKING), m_timer(0), m_fallDistance(0), m_stepsLeft(0) {}
		virtual ~Lemming() {}
		virtual void doSomething();
		virtual bool isKillable() const { return true; }
		virtual bool isSaveable() const { return true; }
		virtual bool isRedirectable() const { return true; }
		virtual bool isBouncable() const { return true; }
		virtual int getFallDistance() const { return m_fallDistance; }
		virtual void launch(int height);
	private:
		enum State {WALKING, FALLING, CLIMBING, BOUNCING};
		static const int WALK_INTERVAL = 4;
		static const int GEN_INTERVAL = 2;
		static const int MAX_FALL_DISTANCE = 5;
		State m_state;
		int m_timer;
		int m_fallDistance;
		int m_stepsLeft;
		bool shouldAct();
		void walk();
		void fall();
		void climb();
		void bounce();
		void attract();
};

class Hazard : public Actor
{
	public:
		Hazard(int imageID, Coord startCoord, StudentWorld* world) : Actor(imageID, startCoord, right, world) {}
		virtual ~Hazard() {}
	protected:
		bool killLemming();
};

class Bonfire : public Hazard
{
	public:
		Bonfire(Coord startCoord, StudentWorld* world) : Hazard(IID_BONFIRE, startCoord, world) {}
		virtual ~Bonfire() {}
		virtual void doSomething();
};

class IceMonster : public Hazard
{
	public:
		IceMonster(Coord startCoord, StudentWorld* world) : Hazard(IID_ICE_MONSTER, startCoord, world), m_timer(0) {}
		virtual ~IceMonster() {}
		virtual void doSomething();
		virtual bool isRedirectable() const { return true; }
	private:
		static const int MOVE_INTERVAL = 10;
		bool shouldAct();
		int m_timer;
};

class Tool : public Actor
{
	public:
		Tool(int imageID, Coord startCoord, StudentWorld* world, int dir = GraphObject::right) : Actor(imageID, startCoord, dir, world) {}
		virtual ~Tool() {}
};

class Launcher : public Tool
{
	public:
		Launcher(int imageID, Coord startCoord, StudentWorld* world) : Tool(imageID, startCoord, world) {}
		virtual ~Launcher() {}
		virtual void doSomething();
	protected:
		virtual int getBounceHeight(Actor* actor) const = 0;
};

class Trampoline : public Launcher
{
	public:
		Trampoline(Coord startCoord, StudentWorld* world) : Launcher(IID_TRAMPOLINE, startCoord, world) {}
		virtual ~Trampoline() {}
	protected:
		virtual int getBounceHeight(Actor* actor) const;
};

class Spring : public Launcher
{
	public:
		Spring(Coord startCoord, StudentWorld* world) : Launcher(IID_SPRING, startCoord, world) {}
		virtual ~Spring() {}
	protected:
		virtual int getBounceHeight(Actor* actor) const { return 15; };
};

class Net : public Tool
{
	public:
		Net(Coord startCoord, StudentWorld* world) : Tool(IID_NET, startCoord, world) {}
		virtual ~Net() {}
		virtual void doSomething() {};
		virtual bool isClimbable() const { return true; }
};

class OneWayDoor : public Tool
{
	public:
		OneWayDoor(Coord startCoord, StudentWorld* world, int dir) : Tool(IID_ONE_WAY_DOOR, startCoord, world, dir) {}
		virtual ~OneWayDoor() {}
		virtual void doSomething();
};

class Pheromone : public Tool
{
	public:
		Pheromone(Coord startCoord, StudentWorld* world) : Tool(IID_PHEROMONE, startCoord, world) {}
		virtual ~Pheromone() {}
		virtual void doSomething() {};
		virtual bool isAttractive() const { return true; }
};
#endif // ACTOR_H