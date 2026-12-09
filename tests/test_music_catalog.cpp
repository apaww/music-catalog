#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "Album.hpp"
#include "CatalogItem.hpp"
#include "MusicCatalog.hpp"
#include "Track.hpp"

TEST(MusicCatalogTest, startsEmpty) {
	MusicCatalog catalog;

	EXPECT_TRUE(catalog.isEmpty());
	EXPECT_EQ(catalog.getSize(), 0u);
	EXPECT_EQ(catalog.getTotalDuration(), 0u);
}

TEST(MusicCatalogTest, addsItems) {
	MusicCatalog catalog;

	catalog.addItem(new Track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194));

	EXPECT_FALSE(catalog.isEmpty());
	EXPECT_EQ(catalog.getSize(), 1u);
}

TEST(MusicCatalogTest, findsItemById) {
	MusicCatalog catalog;

	Track* track = new Track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194);
	catalog.addItem(track);

	EXPECT_EQ(catalog.findItem(track->getItemId()), track);
	EXPECT_EQ(catalog.findItem(999999), nullptr);
}

TEST(MusicCatalogTest, removesItemById) {
	MusicCatalog catalog;

	Track* track = new Track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194);
	catalog.addItem(track);

	unsigned int item_id = track->getItemId();

	EXPECT_TRUE(catalog.removeItem(item_id));
	EXPECT_TRUE(catalog.isEmpty());
	EXPECT_FALSE(catalog.removeItem(item_id));
}

TEST(MusicCatalogTest, searchesByArtistSubstring) {
	MusicCatalog catalog;

	catalog.addItem(new Track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194));
	catalog.addItem(new Album("Discovery", "Daft Punk", 2001));

	EXPECT_EQ(catalog.findByArtist("Daft").size(), 1u);
	EXPECT_EQ(catalog.findByArtist("illie").size(), 1u);
	EXPECT_EQ(catalog.findByArtist("Nobody").size(), 0u);
}

TEST(MusicCatalogTest, searchesGenreInTracksAndAlbums) {
	MusicCatalog catalog;

	catalog.addItem(new Track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194));

	Album* album = new Album("Discovery", "Daft Punk", 2001);
	album->addTrack(Track("One More Time", "Daft Punk", 2001, "Discovery", "house", 320));
	catalog.addItem(album);

	EXPECT_EQ(catalog.findByGenre("house").size(), 1u);
	EXPECT_EQ(catalog.findByGenre("pop").size(), 1u);
	EXPECT_EQ(catalog.findByGenre("jazz").size(), 0u);
}

TEST(MusicCatalogTest, sortsByTitle) {
	MusicCatalog catalog;

	catalog.addItem(new Track("Zebra", "Zed", 2019, "Album", "pop", 100));
	catalog.addItem(new Track("Mango", "Mel", 2019, "Album", "pop", 100));
	catalog.addItem(new Album("Alpha", "Ann", 2001));

	catalog.sortByTitle();

	ASSERT_EQ(catalog.getSize(), 3u);
	EXPECT_EQ(catalog.getItems()[0]->getTitle(), "Alpha");
	EXPECT_EQ(catalog.getItems()[1]->getTitle(), "Mango");
	EXPECT_EQ(catalog.getItems()[2]->getTitle(), "Zebra");
}

TEST(MusicCatalogTest, sumsDurationOfTracksAndAlbums) {
	MusicCatalog catalog;

	catalog.addItem(new Track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194));

	Album* album = new Album("Discovery", "Daft Punk", 2001);
	album->addTrack(Track("One More Time", "Daft Punk", 2001, "Discovery", "house", 320));
	album->addTrack(Track("Aerodynamic", "Daft Punk", 2001, "Discovery", "house", 212));
	catalog.addItem(album);

	EXPECT_EQ(catalog.getTotalDuration(), 726u);
}

TEST(MusicCatalogTest, copyConstructorDeepCopies) {
	MusicCatalog original;

	Album* album = new Album("Discovery", "Daft Punk", 2001);
	album->addTrack(Track("One More Time", "Daft Punk", 2001, "Discovery", "house", 320));
	original.addItem(album);

	MusicCatalog copy(original);

	ASSERT_EQ(copy.getSize(), 1u);
	EXPECT_NE(copy.getItems()[0], original.getItems()[0]);

	Album* copied_album = dynamic_cast<Album*>(copy.getItems()[0]);

	ASSERT_NE(copied_album, nullptr);
	EXPECT_EQ(copied_album->getTrackCount(), 1u);

	EXPECT_TRUE(copy.removeItem(original.getItems()[0]->getItemId()));
	EXPECT_EQ(copy.getSize(), 0u);
	EXPECT_EQ(original.getSize(), 1u);
}

TEST(MusicCatalogTest, assignmentDeepCopiesAndHandlesSelfAssignment) {
	MusicCatalog first;
	first.addItem(new Track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194));

	MusicCatalog second;
	second.addItem(new Track("Zebra", "Zed", 2019, "Album", "pop", 100));

	second = first;

	ASSERT_EQ(second.getSize(), 1u);
	EXPECT_EQ(second.getItems()[0]->getTitle(), "Bad Guy");
	EXPECT_NE(second.getItems()[0], first.getItems()[0]);

	second = second;

	EXPECT_EQ(second.getSize(), 1u);
	EXPECT_EQ(first.getSize(), 1u);
}

TEST(MusicCatalogTest, clearRemovesEverything) {
	MusicCatalog catalog;

	catalog.addItem(new Track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194));
	catalog.addItem(new Album("Discovery", "Daft Punk", 2001));

	catalog.clear();

	EXPECT_TRUE(catalog.isEmpty());
	EXPECT_EQ(catalog.getSize(), 0u);
}

TEST(MusicCatalogTest, printsItemsThroughOperator) {
	MusicCatalog catalog;

	catalog.addItem(new Track("Bad Guy", "Billie Eilish", 2019, "Album", "pop", 194));
	catalog.addItem(new Album("Discovery", "Daft Punk", 2001));

	std::ostringstream output;
	output << catalog;

	EXPECT_NE(output.str().find("Bad Guy"), std::string::npos);
	EXPECT_NE(output.str().find("[Album]"), std::string::npos);
}
