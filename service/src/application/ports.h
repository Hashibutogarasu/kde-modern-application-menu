// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "domain/launcher_binding.h"

#include <optional>

namespace modernappmenu::application
{
class BindingRepository
{
public:
    virtual ~BindingRepository() = default;
    virtual domain::Binding current() const = 0;
    virtual void apply(const domain::Binding &binding) = 0;
};

class OriginalBindingStore
{
public:
    virtual ~OriginalBindingStore() = default;
    virtual std::optional<domain::Binding> load() const = 0;
    virtual void save(const domain::Binding &binding) = 0;
    virtual void clear() = 0;
};

class ShellReloader
{
public:
    virtual ~ShellReloader() = default;
    virtual void reload() = 0;
};
}
