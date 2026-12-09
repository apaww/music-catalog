#include "FileCatalogStorage.hpp"

#include <fstream>
#include <stdexcept>

#include "ItemFactory.hpp"
#include "MusicCatalog.hpp"

void FileCatalogStorage::save(const MusicCatalog& catalog, const std::string& filename) const {
	std::ofstream out(filename);

	if (!out.is_open()) throw std::runtime_error("Cannot open file for writing: " + filename);

	for (CatalogItem* item: catalog.getItems()) item->saveItem(out);

	out.close();
}

void FileCatalogStorage::load(MusicCatalog& catalog, const std::string& filename) const {
	std::ifstream in(filename);

	if (!in.is_open()) throw std::runtime_error("Cannot open file for reading: " + filename);

	catalog.clear();

	std::string line;

	while (std::getline(in, line)) {
		if (line.empty()) continue;

		catalog.addItem(ItemFactory::create(line, in));
	}

	in.close();
}
