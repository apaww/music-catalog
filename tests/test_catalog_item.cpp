#include <gtest/gtest.h>

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Album.hpp"
#include "CatalogItem.hpp"
#include "Track.hpp"

static Album makeAlbum() {
	Album album("Discovery", "Daft Punk", 2001);

	album.addTrack(Track("One More Time", "Daft Punk", 2001, "Discovery", "house", 320));
	album.addTrack(Track("Aerodynamic", "Daft Punk", 2001, "Discovery", "house", 212));

	return album;
}

TEST(TrackTest, storesValidFields) {
	Track track("Bad Guy", "Billie Eilish", 2019, "When We All Fall Asleep", "pop", 194);

	EXPECT_EQ(track.getTitle(), "Bad Guy");
	EXPECT_EQ(track.getArtist(), "Billie Eilish");
	EXPECT_EQ(track.getYear(), 2019u);
	EXPECT_EQ(track.getAlbum(), "When We All Fall Asleep");
	EXPECT_EQ(track.getGenre(), "pop");
	EXPECT_EQ(track.getDuration(), 194u);
	EXPECT_EQ(track.getType(), "Track");
}

TEST(TrackTest, rejectsEmptyTitle) {
	EXPECT_THROW(Track("", "Billie Eilish", 2019, "Album", "pop", 194), std::invalid_argument);
}

TEST(TrackTest, rejectsEmptyArtist) {
	EXPECT_THROW(Track("Bad Guy", "", 2019, "Album", "pop", 194), std::invalid_argument);
}

TEST(TrackTest, rejectsYearBefore1300) {
	EXPECT_THROW(Track("Bad Guy", "Billie Eilish", 1200, "Album", "pop", 194), std::invalid_argument);
}

TEST(TrackTest, rejectsYearAfter2026) {
	EXPECT_THROW(Track("Bad Guy", "Billie Eilish", 2050, "Album", "pop", 194), std::invalid_argument);
}

TEST(TrackTest, rejectsZeroDuration) {
	EXPECT_THROW(Track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 0), std::invalid_argument);
}

TEST(TrackTest, formatsDuration) {
	Track long_track("One More Time", "Daft Punk", 2001, "Discovery", "house", 320);
	Track short_track("Short", "Someone", 2001, "Album", "pop", 65);

	EXPECT_EQ(long_track.getFormattedDuration(), "5:20");
	EXPECT_EQ(short_track.getFormattedDuration(), "1:05");
}

TEST(TrackTest, printsFormattedLine) {
	Track track("Bad Guy", "Billie Eilish", 2019, "When We All Fall Asleep", "pop", 194);

	std::ostringstream output;
	track.printItem(output);

	EXPECT_NE(output.str().find("[Track]"), std::string::npos);
	EXPECT_NE(output.str().find("Bad Guy"), std::string::npos);
	EXPECT_NE(output.str().find("3:14"), std::string::npos);
}

TEST(TrackTest, savesPipeSeparatedLine) {
	Track track("Bad Guy", "Billie Eilish", 2019, "When We All Fall Asleep", "pop", 194);

	std::ostringstream output;
	track.saveItem(output);

	EXPECT_EQ(output.str(), "Track|Bad Guy|Billie Eilish|2019|When We All Fall Asleep|pop|194\n");
}

TEST(TrackTest, cloneKeepsTypeAndFields) {
	Track track("Bad Guy", "Billie Eilish", 2019, "When We All Fall Asleep", "pop", 194);

	CatalogItem* copy = track.clone();

	ASSERT_NE(copy, nullptr);
	EXPECT_NE(copy, &track);
	EXPECT_NE(dynamic_cast<Track*>(copy), nullptr);
	EXPECT_EQ(copy->getTitle(), track.getTitle());
	EXPECT_EQ(copy->getDuration(), track.getDuration());

	delete copy;
}

TEST(TrackTest, playsIntoOutputStream) {
	Track track("Bad Guy", "Billie Eilish", 2019, "When We All Fall Asleep", "pop", 194);

	std::ostringstream output;
	std::streambuf* previous = std::cout.rdbuf(output.rdbuf());

	track.play();

	std::cout.rdbuf(previous);

	EXPECT_NE(output.str().find("Playing track"), std::string::npos);
	EXPECT_NE(output.str().find("Bad Guy"), std::string::npos);
}

TEST(CatalogItemTest, ordersByTitleThenArtist) {
	Track album_track("Alpha", "Zeta", 2019, "First", "pop", 100);
	Track other_track("Beta", "Alpha", 2019, "Second", "pop", 100);
	Track same_title("Alpha", "Alpha", 2019, "Third", "pop", 100);

	EXPECT_TRUE(album_track < other_track);
	EXPECT_TRUE(same_title < album_track);
	EXPECT_FALSE(other_track < album_track);
}

TEST(CatalogItemTest, comparesById) {
	Track first_track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194);
	Track second_track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194);

	EXPECT_TRUE(first_track == first_track);
	EXPECT_FALSE(first_track == second_track);
}

TEST(AlbumTest, sumsDurationsAndStoresTracks) {
	Album album = makeAlbum();

	EXPECT_EQ(album.getTrackCount(), 2u);
	EXPECT_EQ(album.getDuration(), 532u);
	EXPECT_EQ(album.getTrack(1).getTitle(), "Aerodynamic");
	EXPECT_EQ(album.getType(), "Album");
}

TEST(AlbumTest, throwsOnInvalidIndex) {
	Album album = makeAlbum();

	EXPECT_THROW(album.getTrack(5), std::out_of_range);
}

TEST(AlbumTest, savesHeaderAndTracks) {
	Album album = makeAlbum();

	std::ostringstream output;
	album.saveItem(output);

	std::istringstream lines(output.str());
	std::string line;

	ASSERT_TRUE(std::getline(lines, line));
	EXPECT_EQ(line, "Album|Discovery|Daft Punk|2001|2");

	ASSERT_TRUE(std::getline(lines, line));
	EXPECT_EQ(line, "Track|One More Time|Daft Punk|2001|Discovery|house|320");

	ASSERT_TRUE(std::getline(lines, line));
	EXPECT_EQ(line, "Track|Aerodynamic|Daft Punk|2001|Discovery|house|212");
}

TEST(AlbumTest, cloneKeepsTypeAndTracks) {
	Album album = makeAlbum();

	CatalogItem* copy = album.clone();
	Album* copied_album = dynamic_cast<Album*>(copy);

	ASSERT_NE(copied_album, nullptr);
	EXPECT_EQ(copied_album->getTrackCount(), 2u);
	EXPECT_EQ(copied_album->getDuration(), 532u);

	delete copy;
}

TEST(AlbumTest, printsHeaderAndIndentedTracks) {
	Album album = makeAlbum();

	std::ostringstream output;
	album.printItem(output);

	EXPECT_NE(output.str().find("[Album]"), std::string::npos);
	EXPECT_NE(output.str().find("    [Track]"), std::string::npos);
	EXPECT_NE(output.str().find("8:52"), std::string::npos);
}
