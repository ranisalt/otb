common_headers = files('coords.h', 'itemtype.h', 'itemtype_builder.h')
common_sources = files('itemtype.cpp', 'itemtype_builder.cpp')

common_lib = library('common', common_sources,
    dependencies : [boost],
    cpp_args : ['-Wconversion', '-Weffc++', '-Wnon-virtual-dtor']
)

common_dep = declare_dependency(
    link_with : common_lib
)
