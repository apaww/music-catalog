#include "ItemFactory.hpp"

#include <sstream>
#include <stdexcept>

#include "Album.hpp"
#include "Track.hpp"

static std::string readField(std::istringstream& line_stream) {
	std::string field;
	std::getline(line_stream, field, '|');
	return field;
}

CatalogItem* ItemFactory::create(const std::string& line, std::istream& in) {
	std::istringstream line_stream(line);
	std::string type = readField(line_stream);

	if (type == "Track") {
		std::string title = readField(line_stream);
		std::string artist = readField(line_stream);
		std::string year = readField(line_stream);
		std::string album = readField(line_stream);
		std::string genre = readField(line_stream);
		std::string duration = readField(line_stream);

		return new Track(title, artist, std::stoul(year), album, genre, std::stoul(duration));
	}

	if (type == "Album") {
		std::string title = readField(line_stream);
		std::string artist = readField(line_stream);
		std::string year = readField(line_stream);
		unsigned int track_count = std::stoul(readField(line_stream));

		Album* album = new Album(title, artist, std::stoul(year));

		try {
			for (unsigned int i = 0; i < track_count; ++i) {
				std::string child_line;

				if (!std::getline(in, child_line)) throw std::runtime_error("The catalog file contains an incomplete album!");

				std::istringstream child_stream(child_line);

				if (readField(child_stream) != "Track") throw std::runtime_error("The catalog file contains an invalid album track!");

				std::string child_title = readField(child_stream);
				std::string child_artist = readField(child_stream);
				std::string child_year = readField(child_stream);
				std::string child_album = readField(child_stream);
				std::string child_genre = readField(child_stream);
				std::string child_duration = readField(child_stream);

				album->addTrack(Track(child_title, child_artist, std::stoul(child_year), child_album, child_genre, std::stoul(child_duration)));
			}
		} catch (...) {
			delete album;
			throw;
		}

		return album;
	}

	throw std::runtime_error("Unknown line type in the catalog file: " + type);
}
