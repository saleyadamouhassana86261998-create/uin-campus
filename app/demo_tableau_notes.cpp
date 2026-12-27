#include "uincampus/tableau_notes.hpp"

#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);

int main() {
    // Construction
    TableauNotes a{3};
    a[0] = 12.0;
    a[1] = 15.0;
    a[2] = 9.0;

    // Copie
    TableauNotes b = a;
    b[0] = 20.0;
    assert(a[0] == 12.0);

    // Affectation par copie
    TableauNotes c{1};
    c = a;
    assert(c.taille() == 3 && c[2] == 9.0);

    // Auto-affectation
    c = c;
    assert(c.taille() == 3);

    // Déplacement
    TableauNotes d = std::move(c);
    assert(d.taille() == 3);
    assert(c.taille() == 0);

    // Auto-affectation par déplacement
    d = std::move(d);
    assert(d.taille() == 3);

    // Affectation par déplacement
    TableauNotes e{2};
    e = std::move(d);
    assert(e.taille() == 3);
    assert(d.taille() == 0);

    // Destruction et réallocations
    std::vector<TableauNotes> v;

    for (int i = 0; i < 100; ++i) {
        v.push_back(TableauNotes{50});
    }

    assert(v.size() == 100);
}
