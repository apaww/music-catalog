#include "MusicCatalog.hpp"

unsigned int CatalogItem::last_id = 0;

std::ostream& operator<<(std::ostream& os, const CatalogItem& item) {
	item.printItem(os);
	return os;
}

MusicCatalog::MusicCatalog(): items() {}

MusicCatalog::MusicCatalog(const MusicCatalog& other) {
	copyItems(other);
}

MusicCatalog& MusicCatalog::operator=(const MusicCatalog& other) {
	if (this != &other) {
		clear();
		copyItems(other);
	}

	return *this;
}

MusicCatalog::~MusicCatalog() {
	clear();
}

std::ostream& operator<<(std::ostream& os, const MusicCatalog& catalog) {
	catalog.printAll(os);

	return os;
}

void MusicCatalog::copyItems(const MusicCatalog& other) {
	for (CatalogItem* item: other.items) items.push_back(item->clone());
}
