xml_headers = files('items.h', 'lexical_cast.h', 'parse_type.h')
xml_sources = files('items.cpp', 'parse_type.cpp')

xml = library('xml', xml_sources,
    dependencies : [common_dep],
    cpp_args : ['-Wconversion', '-Weffc++']
)
