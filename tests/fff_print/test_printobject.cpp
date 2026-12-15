#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>

#include "libslic3r/libslic3r.h"
#include "libslic3r/Print.hpp"
#include "libslic3r/Layer.hpp"

#include "test_data.hpp"

using namespace Slic3r;
using namespace Slic3r::Test;

SCENARIO("PrintObject: object layer heights", "[PrintObject]") {
    GIVEN("20mm cube and default initial config, initial layer height of 2mm") {
        WHEN("generate_object_layers() is called for 2mm layer heights and nozzle diameter of 3mm") {
            Slic3r::Print print;
            Slic3r::Test::init_and_process_print({TestMesh::cube_20x20x20}, print, {
                { "initial_layer_print_height", 2 },
				{ "layer_height", 		2 },
	            { "nozzle_diameter", 	3 }
	        });
            ConstLayerPtrsAdaptor layers = print.objects().front()->layers();
            THEN("The output vector has 10 entries") {
                REQUIRE(layers.size() == 10);
            }
            AND_THEN("Each layer is approximately 2mm above the previous Z") {
                coordf_t last = 0.0;
                for (size_t i = 0; i < layers.size(); ++ i) {
                    REQUIRE_THAT((layers[i]->print_z - last), WithinRel(2.0, 0.001));
                    last = layers[i]->print_z;
                }
            }
        }
        WHEN("generate_object_layers() is called for 10mm layer heights and nozzle diameter of 11mm") {
            Slic3r::Print print;
            Slic3r::Test::init_and_process_print({TestMesh::cube_20x20x20}, print, {
                { "initial_layer_print_height", 2 },
				{ "layer_height", 		10 },
	            { "nozzle_diameter", 	11 }
	        });
            ConstLayerPtrsAdaptor layers = print.objects().front()->layers();
			THEN("The output vector has 3 entries") {
                REQUIRE(layers.size() == 3);
            }
            AND_THEN("Layer 0 is at 2mm") {
                REQUIRE_THAT(layers.front()->print_z, WithinRel(2.0, 0.001));
            }
            AND_THEN("Layer 1 is at 12mm") {
                REQUIRE_THAT(layers[1]->print_z, WithinRel(12.0, 0.001));
            }
        }
        WHEN("generate_object_layers() is called for 15mm layer heights and nozzle diameter of 16mm") {
            Slic3r::Print print;
            Slic3r::Test::init_and_process_print({TestMesh::cube_20x20x20}, print, {
                { "initial_layer_print_height", 2 },
				{ "layer_height", 		15 },
	            { "nozzle_diameter", 	16 }
	        });
            ConstLayerPtrsAdaptor layers = print.objects().front()->layers();
			THEN("The output vector has 2 entries") {
                REQUIRE(layers.size() == 2);
            }
            AND_THEN("Layer 0 is at 2mm") {
                REQUIRE_THAT(layers[0]->print_z, WithinRel(2.0, 0.001));
            }
            AND_THEN("Layer 1 is at 17mm") {
                REQUIRE_THAT(layers[1]->print_z, WithinRel(17.0, 0.001));
            }
        }
#if 0
        WHEN("generate_object_layers() is called for 15mm layer heights and nozzle diameter of 5mm") {
            Slic3r::Print print;
            Slic3r::Test::init_and_process_print({TestMesh::cube_20x20x20}, print, {
                { "initial_layer_print_height", 2 },
				{ "layer_height", 		15 },
	            { "nozzle_diameter", 	5 }
	        });
			const std::vector<Slic3r::Layer*> &layers = print.objects().front()->layers();
			THEN("The layer height is limited to 5mm.") {
                CHECK(layers.size() == 5);
                coordf_t last = 2.0;
                for (size_t i = 1; i < layers.size(); i++) {
                    REQUIRE_THAT((layers[i]->print_z - last), WithinRel(5.0, 0.001));
                    last = layers[i]->print_z;
                }
            }
        }
#endif
    }
}

TEST_CASE("First layer bounds cover grouped copies", "[PrintObject][Regression]")
{
    DynamicPrintConfig config = default_print_config();
    config.set_deserialize_strict({{"layer_height", 0.2},
                                   {"initial_layer_print_height", 0.2},
                                   {"brim_type", "no_brim"},
                                   {"skirt_loops", 0}});
    Print print;
    Model model;
    init_print({TestMesh::cube_20x20x20}, print, model, config);
    auto *object = model.objects.front();
    object->instances.front()->set_offset(Vec3d(80., 80., 0.));
    print.apply(model, config);
    print.process();
    REQUIRE(print.objects().size() == 1);
    float area = 0.f, height = 0.f;
    std::string name;
    const auto single = print.objects().front()->get_first_layer_bbox(area, height, name);
    REQUIRE(single.defined);
    object->add_instance(*object->instances.front())->set_offset(Vec3d(120., 120., 0.));
    print.apply(model, config);
    print.process();
    REQUIRE(print.objects().size() == 1);
    REQUIRE(print.objects().front()->instances().size() == 2);
    const auto both = print.objects().front()->get_first_layer_bbox(area, height, name);
    REQUIRE(both.defined);
    CHECK(std::abs(both.min.x() - single.min.x()) <= scaled(0.01));
    CHECK(std::abs(both.min.y() - single.min.y()) <= scaled(0.01));
    CHECK(std::abs(both.max.x() - single.max.x() - scaled(40.)) <= scaled(0.01));
    CHECK(std::abs(both.max.y() - single.max.y() - scaled(40.)) <= scaled(0.01));
}
