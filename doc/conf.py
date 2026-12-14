# Configuration file for the Sphinx documentation builder.
#
# For the full list of built-in configuration values, see the documentation:
# https://www.sphinx-doc.org/en/master/usage/configuration.html

# -- Project information -----------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#project-information

project = 'Variax'
copyright = '2026, Martijn Braam'
author = 'Martijn Braam'
release = '0.1'

# -- General configuration ---------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#general-configuration

extensions = []

templates_path = ['_templates']
exclude_patterns = ['_build', 'Thumbs.db', '.DS_Store']



# -- Options for HTML output -------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#options-for-html-output

html_theme = 'agogo'
html_static_path = ['_static']

from pygments.lexer import RegexLexer
from pygments import token
from sphinx.highlighting import lexers

class SysExLexer(RegexLexer):
    name = 'SysEx'

    tokens = {
        'root': [
            (r'F0 00 01 0C 07 05', token.Comment, 'cmd'),
            (r'\s', token.Whitespace),
        ],
        'cmd': [
            (r'[a-zA-Z0-9]+', token.Operator, 'command'),
            (r'\s', token.Whitespace),
        ],
        'command': [
            (r'F7', token.Comment, 'help'),
            (r'\$[a-zA-Z0-9]+', token.Keyword),
            (r'[a-zA-Z0-9]+', token.Name),
            (r'\s', token.Whitespace),
        ],
        'help': [
            (r'\$[a-zA-Z0-9\.]+', token.Keyword),
            (r'(u|i)(24|16|8|32|48|64)', token.Number),
            (r'bool', token.Number),
            (r'[0-9]', token.Number),
            (r'\w', token.Text),
            (r'[\-\.\',]', token.Text),
            (r'\s', token.Whitespace),
        ]
    }

class OnlyNullLexer(RegexLexer):
    name = 'OnlyNull'

    tokens = {
        'root': [
            (r'00', token.Comment),
            (r'.', token.Text),
        ],
    }


lexers['SysEx'] = SysExLexer(startinline=True)
lexers['OnlyNull'] = OnlyNullLexer(startinline=True)