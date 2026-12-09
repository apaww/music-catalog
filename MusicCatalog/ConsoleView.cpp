#include "ConsoleView.hpp"

#include <iostream>
#include <stdexcept>

#if defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#endif

static const size_t MENU_WIDTH = 30;

static const std::vector<std::string> MENU_LABELS = {
	"Add track",
	"Add album",
	"Show catalog",
	"Remove item",
	"Search by artist",
	"Filter by genre",
	"Sort by title",
	"Play item",
	"Save catalog",
	"Load catalog"
};

static std::string padText(const std::string& text, size_t width) {
	if (text.size() >= width) return text;
	return text + std::string(width - text.size(), ' ');
}

static std::string centerText(const std::string& text, size_t width) {
	if (text.size() >= width) return text;

	size_t left = (width - text.size()) / 2;
	return std::string(left, ' ') + text + std::string(width - text.size() - left, ' ');
}

static bool isInteractive() {
#if defined(__unix__) || defined(__APPLE__)
	return isatty(STDOUT_FILENO) != 0;
#else
	return false;
#endif
}

static std::string highlighted(const std::string& text) {
    if (!isInteractive()) {
        return text;
    }

	return "\033[7m" + text + "\033[0m";
}

static void clearScreen() {
    if (!isInteractive()) {
        return;
    }

	std::cout << "\033[2J\033[H";
}

static void printBorder() {
	std::cout << "+" << std::string(MENU_WIDTH + 2, '-') << "+" << std::endl;
}

static void printRow(const std::string& text) {
	std::cout << "| " << padText(text, MENU_WIDTH) << " |" << std::endl;
}

void ConsoleView::printMenu() const {
	clearScreen();
	std::cout << std::endl;
	printBorder();
	printRow(centerText("MUSIC CATALOG", MENU_WIDTH));
	printBorder();

	for (size_t i = 0; i < MENU_LABELS.size(); ++i) {
		printRow("[" + std::to_string(i + 1) + "] " + MENU_LABELS[i]);
	}

	printBorder();
	printRow("[0] Exit");
	printBorder();
	std::cout << "Command: ";
}

void ConsoleView::printPressed(int command) const {
	if (command == 0) {
		std::cout << highlighted("[0] Exit") << std::endl;
		return;
	}

	if (command < 1 || command > static_cast<int>(MENU_LABELS.size())) return;

	std::cout << highlighted("[" + std::to_string(command) + "] " + MENU_LABELS[command - 1]) << std::endl;
}

unsigned int ConsoleView::readNumber() const {
	std::string line;
	std::getline(std::cin, line);

	try {
		return std::stoul(line);
	} catch (const std::exception&) {
		throw std::runtime_error("Please enter a number!");
	}
}

std::string ConsoleView::readText(const std::string& prompt) const {
	std::cout << prompt;

	std::string text;
	std::getline(std::cin, text);

	return text;
}

void ConsoleView::addTrack() {
	std::string title = readText("Title: ");
	std::string artist = readText("Artist: ");
	std::cout << "Year: ";
	unsigned int year = readNumber();
	std::string album = readText("Album: ");
	std::string genre = readText("Genre: ");
	std::cout << "Duration in seconds: ";
	unsigned int duration = readNumber();

	catalog.addItem(new Track(title, artist, year, album, genre, duration));
	std::cout << "Track added." << std::endl;
}

void ConsoleView::addAlbum() {
	std::string title = readText("Album title: ");
	std::string artist = readText("Artist: ");
	std::cout << "Year: ";
	unsigned int year = readNumber();
	std::cout << "Number of tracks: ";
	unsigned int track_count = readNumber();

	Album* album = new Album(title, artist, year);

	try {
		for (unsigned int i = 0; i < track_count; ++i) {
			std::string number = std::to_string(i + 1);

			std::string track_title = readText("Track " + number + " title: ");
			std::string genre = readText("Track " + number + " genre: ");
			std::cout << "Track " << number << " duration in seconds: ";
			unsigned int duration = readNumber();

			album->addTrack(Track(track_title, artist, year, title, genre, duration));
		}
	} catch (...) {
		delete album;
		throw;
	}

	catalog.addItem(album);
	std::cout << "Album added." << std::endl;
}

void ConsoleView::showCatalog() const {
	if (catalog.isEmpty()) {
		std::cout << "The catalog is empty." << std::endl;
		return;
	}

	std::cout << std::endl;
	std::cout << catalog;
	std::cout << "Total items: " << catalog.getSize() << ", total duration: " << catalog.getTotalDuration() << " seconds" << std::endl;
}

void ConsoleView::removeItem() {
	std::cout << "Item id: ";
	unsigned int item_id = readNumber();

	if (catalog.removeItem(item_id)) std::cout << "Item removed." << std::endl;
	else std::cout << "There is no item with id " << item_id << "." << std::endl;
}

void ConsoleView::showItems(const std::vector<CatalogItem*>& items) const {
	if (items.empty()) {
		std::cout << "Nothing found." << std::endl;
		return;
	}

    for (CatalogItem* item: items) {
        item->printItem();
    }
}

void ConsoleView::searchByArtist() const {
	std::string artist = readText("Artist: ");
	showItems(catalog.findByArtist(artist));
}

void ConsoleView::filterByGenre() const {
	std::string genre = readText("Genre: ");
	showItems(catalog.findByGenre(genre));
}

void ConsoleView::playItem() const {
	std::cout << "Item id: ";
	unsigned int item_id = readNumber();

	CatalogItem* item = catalog.findItem(item_id);

	if (item == nullptr) {
		std::cout << "There is no item with id " << item_id << "." << std::endl;
		return;
	}

	item->play();
}

void ConsoleView::saveCatalog() const {
	std::string filename = readText("File name: ");
	storage.save(catalog, filename);
	std::cout << "Catalog saved into " << filename << "." << std::endl;
}

void ConsoleView::loadCatalog() const {
	std::string filename = readText("File name: ");
	storage.load(catalog, filename);
	std::cout << "Catalog loaded from " << filename << "." << std::endl;
}

void ConsoleView::handleCommand(int command) {
	switch (command) {
        case 1:
            addTrack();
            break;
        case 2:
            addAlbum();
            break;
        case 3:
            showCatalog();
            break;
        case 4:
            removeItem();
            break;
        case 5:
            searchByArtist();
            break;
        case 6:
            filterByGenre();
            break;
        case 7:
            catalog.sortByTitle();
            std::cout << "Catalog sorted by title." << std::endl;
            break;
        case 8:
            playItem();
            break;
        case 9:
            saveCatalog();
            break;
        case 10:
            loadCatalog();
            break;
        default:
            std::cout << "Unknown command." << std::endl;
            break;
	}
}

void ConsoleView::run() {
	while (!std::cin.eof()) {
		printMenu();

		try {
			int command = readNumber();

			printPressed(command);

			if (command == 0) break;

			std::cout << std::endl;
			handleCommand(command);
		} catch (const std::exception& e) {
			std::cout << std::endl << e.what() << std::endl;
		}

		if (isInteractive()) {
			std::cout << "Press Enter to continue..." << std::flush;

			std::string line;
			std::getline(std::cin, line);
		}
	}

    std::cout << std::endl << "See you next time!" << std::endl;
}
