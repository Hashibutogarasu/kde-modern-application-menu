// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "menu_listing.h"

#include "domain/app_filter.h"
#include "domain/index_key.h"

namespace modernappmenu::application
{
MenuListing buildListing(const AppSource &source, domain::SortMode mode, const QString &query)
{
    MenuListing listing;
    listing.entries = domain::orderApps(domain::filterApps(source.all(), query), mode);
    listing.hasIndex = domain::hasIndex(mode);
    if (listing.hasIndex) {
        listing.slots = domain::indexSlots(listing.entries);
        listing.indexKeys = domain::indexKeyOrder(mode);
    }
    return listing;
}
}
