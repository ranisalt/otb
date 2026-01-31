project('otbm', 'cpp',
    license: [ 'mit' ],
    default_options: [ 'cpp_std=c++23' ],
)

boost = dependency('boost', modules : ['container', 'iostreams'])

subdir('common')
subdir('otb')
subdir('xml')

run_target('format',
    command: ['clang-format', '-i', '-style=file',
        common_headers, common_sources,
        otb_headers, otb_sources,
        xml_headers, xml_sources,
    ]
)

example = executable('otb-to-xml', 'otb-to-xml.cpp',
    dependencies : [common_dep],
    link_with : [otb, xml],
    cpp_args : ['-Wconversion', '-Weffc++', '-Wnon-virtual-dtor']
)
