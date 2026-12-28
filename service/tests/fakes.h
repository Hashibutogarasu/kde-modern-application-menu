// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "application/ports.h"

namespace fakes
{
class InMemoryBindings : public modernappmenu::application::BindingRepository
{
public:
    modernappmenu::domain::Binding value;

    modernappmenu::domain::Binding current() const override
    {
        return value;
    }
    void apply(const modernappmenu::domain::Binding &binding) override
    {
        value = binding;
    }
};

class InMemoryStore : public modernappmenu::application::OriginalBindingStore
{
public:
    std::optional<modernappmenu::domain::Binding> saved;

    std::optional<modernappmenu::domain::Binding> load() const override
    {
        return saved;
    }
    void save(const modernappmenu::domain::Binding &binding) override
    {
        saved = binding;
    }
    void clear() override
    {
        saved.reset();
    }
};

class CountingReloader : public modernappmenu::application::ShellReloader
{
public:
    int reloads = 0;

    void reload() override
    {
        ++reloads;
    }
};
}
