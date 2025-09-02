# Valid XSD finder

[![c library][c-badge]][c-link]
[![c++ executable][cpp-badge]][cpp-link]
[![github repo][github-badge]][cpp-link]
[![Coffee][buy-me-coffee]][coffee]
[![MIT license][mit-badge]][mit-link]

This program is a script which loops through all XSD files in a directory structure 
recursively and validates each file using [libxml2][libxml2-repo].
The program loops through all files in the provided directory and validates any file with the
`.xsd` extension. If the file is valid, then it is added to the list of valid files. 

This program was designed to obtain a list of valid XSD files from the
[xsdtests repository][xsdtests-repo], which contains several thousand XSD files.
Some of the files in this repository cause `libxml2` to halt during validation.
Additional arguments can therefore be used to specify files to ignore.

Usage:
```bash
  ./finder directory ignore_file1 ignore_file2 > valid.txt 2> /dev/null
```
This outputs the valid file list for all XSD files in `directory` to `valid.txt`,
ignoring the files `ignore_file1`, `ignore_file2` and suppresses any errors from `libxml2`.

[libxml2-repo]: https://gitlab.gnome.org/GNOME/libxml2
[c-link]: https://gitlab.gnome.org/GNOME/libxml2
[cpp-link]: https://github.com/zwill22/valid_xsd_finder
[mit-link]: https://github.com/zwill22/valid_xsd_finder/LICENSE
[coffee]: https://coff.ee/zmwill
[xsdtests-repo]: https://github.com/w3c/xsdtests

[c-badge]: https://img.shields.io/badge/C-00599C?logo=c&logoColor=white
[cpp-badge]: https://img.shields.io/badge/C++-%2300599C.svg?logo=c%2B%2B&logoColor=white
[buy-me-coffee]: https://img.shields.io/badge/Buy_Me_A_Coffee-FFDD00?logo=buy-me-a-coffee&logoColor=black
[github-badge]: https://img.shields.io/badge/GitHub-%23121011.svg?logo=github&logoColor=white
[mit-badge]: https://img.shields.io/github/license/zwill22/libxml2-rs