otb_headers = files('file.h', 'items.h', 'map.h', 'stream.h')
otb_sources = files('file.cpp', 'items.cpp', 'map.cpp', 'stream.cpp')

otb = library('otb', otb_sources,
    dependencies : [boost, common_dep],
    cpp_args : ['-Wconversion', '-Weffc++', '-Wnon-virtual-dtor']
)
