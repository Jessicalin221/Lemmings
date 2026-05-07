#ifndef STUDENTWORLD_H_
#define STUDENTWORLD_H_

#include "GameWorld.h"
#include "Level.h"
#include "Coord.h"
#include "Actor.h"
#include <vector>
#include <string>

class StudentWorld : public GameWorld
{
	public:
		StudentWorld(std::string assetPath);
		virtual ~StudentWorld();
		virtual int init();
		virtual int move();
		virtual void cleanUp();
		bool isBlocked(Coord coord) const;
		bool isEmpty(Coord coord) const;
		bool killLemmingAt(Coord coord);
	    void saveLemmingAt(Coord coord);
		void redirectActorAt(Coord coord, int dir);
		bool maxLemmings() { return m_lemsSpawned >= MAX_LEMMINGS; }
		void recordLemming() { m_lemsSpawned++; }
		void recordDeath() { m_lemsDead++; }
		void recordSave() { m_lemsSaved++; }
		void addActor(Actor* actor) { m_actors.push_back(actor); }
		void removeActor();
		bool findAttractor(Coord coord, int& dir) const;
		Actor* checkClimb(Coord coord) const;
		Actor* checkBounce(Coord coord) const;
	private:
		static const int STARTING_TICKS = 2000;
		static const int MAX_LEMMINGS = 10;
		static const int DEATHS = 6;
		static const int SAVES = 5;
		std::string buildFileName() const;
		void createActor(Coord temp, Level::MazeEntry item);
		void updateDisplay();
		std::string getToolsDisplay() const;
		std::vector<Actor*> m_actors;
		Player* m_player;
		int m_timer;
		int m_lemsSaved;
		int m_lemsDead;
		int m_lemsSpawned;
};

#endif // STUDENTWORLD_H_
