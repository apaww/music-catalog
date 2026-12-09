#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Album.hpp"
#include "CatalogItem.hpp"
#include "FileCatalogStorage.hpp"
#include "ItemFactory.hpp"
#include "MusicCatalog.hpp"
#include "Track.hpp"

static const std::string TEST_FILE = "gtest_catalog_tmp.txt";

static void fillCatalog(MusicCatalog& catalog) {
	catalog.addItem(new Track("Bad Guy", "Billie Eilish", 2019, "When We All Fall Asleep", "pop", 194));

	Album* album = new Album("Discovery", "Daft Punk", 2001);
	album->addTrack(Track("One More Time", "Daft Punk", 2001, "Discovery", "house", 320));
	album->addTrack(Track("Aerodynamic", "Daft Punk", 2001, "Discovery", "house", 212));

	catalog.addItem(album);
}

static void writeFile(const std::string& filename, const std::string& content) {
	std::ofstream output(filename);
	output << content;
	output.close();
}

TEST(FileCatalogStorageTest, savesItemsAsPipeLines) {
	MusicCatalog catalog;
	fillCatalog(catalog);

	FileCatalogStorage storage;
	storage.save(catalog, TEST_FILE);

	std::ifstream input(TEST_FILE);
	ASSERT_TRUE(input.is_open());

	std::string line;
	ASSERT_TRUE(std::getline(input, line));
	EXPECT_EQ(line, "Track|Bad Guy|Billie Eilish|2019|When We All Fall Asleep|pop|194");

	int remaining_lines = 0;
	while (std::getline(input, line)) ++remaining_lines;

	EXPECT_EQ(remaining_lines, 3);

	input.close();
	std::remove(TEST_FILE.c_str());
}

TEST(FileCatalogStorageTest, loadsWhatWasSaved) {
	MusicCatalog original;
	fillCatalog(original);

	FileCatalogStorage storage;
	storage.save(original, TEST_FILE);

	MusicCatalog loaded;
	storage.load(loaded, TEST_FILE);

	ASSERT_EQ(loaded.getSize(), 2u);
	EXPECT_EQ(loaded.getTotalDuration(), 726u);
	EXPECT_EQ(loaded.getItems()[0]->getTitle(), "Bad Guy");

	const Album* album = dynamic_cast<const Album*>(loaded.getItems()[1]);

	ASSERT_NE(album, nullptr);
	EXPECT_EQ(album->getTrackCount(), 2u);
	EXPECT_EQ(album->getTrack(0).getGenre(), "house");

	std::remove(TEST_FILE.c_str());
}

TEST(FileCatalogStorageTest, loadReplacesExistingItems) {
	MusicCatalog source;
	fillCatalog(source);

	FileCatalogStorage storage;
	storage.save(source, TEST_FILE);

	MusicCatalog target;
	target.addItem(new Track("Old Song", "Old Artist", 2000, "Old Album", "pop", 100));

	storage.load(target, TEST_FILE);

	EXPECT_EQ(target.getSize(), 2u);
	EXPECT_EQ(target.findByArtist("Old Artist").size(), 0u);

	std::remove(TEST_FILE.c_str());
}

TEST(FileCatalogStorageTest, throwsWhenFileIsMissing) {
	MusicCatalog catalog;
	FileCatalogStorage storage;

	EXPECT_THROW(storage.load(catalog, "gtest_missing_file.txt"), std::runtime_error);
}

TEST(FileCatalogStorageTest, throwsOnUnknownLineType) {
	MusicCatalog catalog;
	FileCatalogStorage storage;

	writeFile(TEST_FILE, "Playlist|My Mix\n");

	EXPECT_THROW(storage.load(catalog, TEST_FILE), std::runtime_error);

	std::remove(TEST_FILE.c_str());
}

TEST(FileCatalogStorageTest, throwsOnIncompleteAlbum) {
	MusicCatalog catalog;
	FileCatalogStorage storage;

	writeFile(TEST_FILE, "Album|Discovery|Daft Punk|2001|2\n");

	EXPECT_THROW(storage.load(catalog, TEST_FILE), std::runtime_error);

	std::remove(TEST_FILE.c_str());
}

TEST(ItemFactoryTest, createsTrackFromLine) {
	std::istringstream children("");

	CatalogItem* item = ItemFactory::create("Track|Bad Guy|Billie Eilish|2019|When We All Fall Asleep|pop|194", children);
	Track* track = dynamic_cast<Track*>(item);

	ASSERT_NE(track, nullptr);
	EXPECT_EQ(track->getTitle(), "Bad Guy");
	EXPECT_EQ(track->getDuration(), 194u);

	delete item;
}

TEST(ItemFactoryTest, createsAlbumWithChildren) {
	std::istringstream children(
		"Track|One More Time|Daft Punk|2001|Discovery|house|320\n"
		"Track|Aerodynamic|Daft Punk|2001|Discovery|house|212\n");

	CatalogItem* item = ItemFactory::create("Album|Discovery|Daft Punk|2001|2", children);
	Album* album = dynamic_cast<Album*>(item);

	ASSERT_NE(album, nullptr);
	EXPECT_EQ(album->getTrackCount(), 2u);
	EXPECT_EQ(album->getDuration(), 532u);

	delete item;
}

TEST(ItemFactoryTest, rejectsUnknownType) {
	std::istringstream children("");

	EXPECT_THROW(ItemFactory::create("Playlist|My Mix|Daft Punk|2001|2", children), std::runtime_error);
}
