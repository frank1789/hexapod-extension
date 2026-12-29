load("@//third_party:godot_bindings.bzl", "godot_cpp_bindings")
load("@rules_cc//cc:defs.bzl", "cc_library")

godot_cpp_bindings(
    name = "generated_bindings",
    api_json = "gdextension/extension_api-4-3.json",
    generator = "binding_generator.py",
    interface_header_generator = "make_interface_header.py",
    interface_json = "gdextension/gdextension_interface.json",
    precision = "single",
)

cc_library(
    name = "godot",
    srcs = glob(["src/**/*.cpp"]) + [":generated_bindings"],
    hdrs = glob([
        "include/**/*.hpp",
        "include/**/*.h",
        "include/**/*.inc",
    ]) + [":generated_bindings"],
    copts = select({
        "@platforms//os:windows": [
            "/std:c++17",
            "/EHsc",
        ],
        "//conditions:default": [
            "-std=c++17",
            "-fPIC",
        ],
    }),
    defines = ["GDEXTENSION"],
    includes = [
        "generated_bindings/gen/include",
        "include",
    ],
    visibility = ["//visibility:public"],
)
