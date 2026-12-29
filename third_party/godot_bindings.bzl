# third_party/godot_bindings.bzl

def _godot_cpp_bindings_impl(ctx):
    out_dir = ctx.actions.declare_directory(ctx.label.name)

    script = """
import sys
from pathlib import Path

script_dir = Path("{generator}").resolve().parent
sys.path.insert(0, str(script_dir))

import binding_generator

binding_generator.generate_bindings(
    api_filepath="{api_json}",
    use_template_get_node={use_template_get_node},
    bits="{bits}",
    precision="{precision}",
    output_dir="{out_dir}",
    interface_filepath="{interface_json}",
)
""".format(
        generator = ctx.file.generator.path,
        api_json = ctx.file.api_json.path,
        use_template_get_node = "True" if ctx.attr.use_template_get_node else "False",
        bits = ctx.attr.bits,
        precision = ctx.attr.precision,
        out_dir = out_dir.path,
        interface_json = ctx.file.interface_json.path,
    )

    ctx.actions.run_shell(
        inputs = [
            ctx.file.api_json,
            ctx.file.interface_json,
            ctx.file.generator,
            ctx.file.interface_header_generator,
        ],
        outputs = [out_dir],
        command = 'python3 -c "$1"',
        arguments = [script],
        mnemonic = "GodotCppBindings",
        progress_message = "Generating godot-cpp C++ bindings",
    )

    return [DefaultInfo(files = depset([out_dir]))]

godot_cpp_bindings = rule(
    implementation = _godot_cpp_bindings_impl,
    attrs = {
        "api_json": attr.label(
            allow_single_file = [".json"],
            mandatory = True,
        ),
        "interface_json": attr.label(
            allow_single_file = [".json"],
            mandatory = True,
        ),
        "generator": attr.label(
            allow_single_file = [".py"],
            mandatory = True,
        ),
        "interface_header_generator": attr.label(
            allow_single_file = [".py"],
            mandatory = True,
        ),
        "use_template_get_node": attr.bool(default = True),
        "bits": attr.string(default = "64", values = ["32", "64"]),
        "precision": attr.string(default = "single", values = ["single", "double"]),
    },
)
