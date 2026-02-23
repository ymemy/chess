#include "Bishop.hpp"

namespace model {
	PlayablePositions& Bishop::getPlayablePosition()
	{
		return unfilteredPlayablePosition_;
	}

	void Bishop::updateUnfilteredPlayablePosition(const Position& position)
	{
		unfilteredPlayablePosition_.clear();

		Direction northEast = Direction(1, 1);
		Direction southEast = Direction(1, -1);
		Direction norhtWest = Direction(-1, 1);
		Direction southWest = Direction(-1, -1);

		for (int i = 0; i < 15; ++i) {
			unfilteredPlayablePosition_.push_back(position + northEast);
			unfilteredPlayablePosition_.push_back(position + southEast);
			unfilteredPlayablePosition_.push_back(position + norhtWest);
			unfilteredPlayablePosition_.push_back(position + southWest);

			norhtWest += norhtWest;
			southEast += southEast;
			southWest += southWest;
			northEast += northEast;
		}
	}

	void Bishop::move (Position& position)
	{
		updatePosition(position);
	}

	void Bishop::updatePosition(const Position& position)
	{
		position_ = position;
	}
}