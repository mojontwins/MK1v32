#!/usr/bin/env python3
# MTE MK1 v3.2 - check_engine.py
# Copyleft 2026 The Mojon Twins
#
# Checks that the games carry an exact copy of their engine: for each file in
# the engine's engine_files.txt, the game's copy in its dev/ must be the same,
# but for the blocks marked as the game's own:
#
#	// UWOL ONLY: why
#	...
#	// UWOL ONLY END
#
# (in pure assembly files, such as system/tilemap_conf.asm, with ; instead of //)
#
# or a single line with the mark as a comment at its end (code before the //).
# Line endings and trailing spaces don't count.
#
#   check_engine.py [--engine DIR] [--quiet] [GAME_DIR...]
#
#   --engine DIR   the engine to check against (default: exp/src)
#   GAME_DIR       games to check, as paths or names in exp/ (default: every game with a dev/,
#                  exp/ramiros/games/* included, but exp/src and julifrustris)
#
# Prints, per game and file, OK or the lines that differ outside the marks.
# Exit code 1 if anything differs.

import os, re, sys, difflib, glob

HERE = os.path.dirname (os.path.abspath (__file__))
MARK = re.compile (r'(?://|;)\s*([A-Z0-9_]+) ONLY\b(?!\s+END)')
MARK_END = re.compile (r'(?://|;)\s*([A-Z0-9_]+) ONLY END\b')
SKIP = { 'src', 'julifrustris' }

def read_lines (path):
	with open (path, 'rb') as f:
		data = f.read ().decode ('latin-1')
	return [l.rstrip () for l in data.replace ('\r\n', '\n').split ('\n')]

def engine_files (engine):
	files = []
	for l in read_lines (os.path.join (engine, 'engine_files.txt')):
		l = l.strip ()
		if l and not l.startswith ('#'):
			files.append (l)
	return files

def marked_lines (lines):
	# Returns (set of marked line indexes, list of problems)
	marked = set ()
	problems = []
	open_mark = None
	for i, l in enumerate (lines):
		m_end = MARK_END.search (l)
		m = MARK.search (l)
		if m_end:
			if open_mark is None or open_mark [0] != m_end.group (1):
				problems.append ('line %d: END without its start' % (i + 1))
			else:
				marked.update (range (open_mark [1], i + 1))
				open_mark = None
		elif m:
			if l [:m.start ()].strip ():
				marked.add (i) 				# Code before the mark: one line
			elif open_mark is None:
				open_mark = (m.group (1), i)
			else:
				marked.add (i) 				# A mark inside a block: part of it
	if open_mark:
		problems.append ('line %d: %s ONLY without END' % (open_mark [1] + 1, open_mark [0]))
		marked.update (range (open_mark [1], len (lines)))
	return marked, problems

def check_file (eng_path, game_path):
	# Returns a list of messages (empty: OK)
	if not os.path.exists (game_path):
		return ['missing']
	a = read_lines (eng_path)
	b = read_lines (game_path)
	if a == b:
		return []
	marked, problems = marked_lines (b)
	out = list (problems)
	bad = []
	for tag, i1, i2, j1, j2 in difflib.SequenceMatcher (None, a, b, autojunk = False).get_opcodes ():
		if tag == 'equal':
			continue
		if j2 > j1:
			lines = [j for j in range (j1, j2) if j not in marked]
		else:
			# Lines only in the engine: fine if they go where a marked block is
			lines = [] if (j1 in marked or j1 - 1 in marked) else [j1]
		bad += lines
	if bad:
		runs = []
		for j in sorted (set (bad)):
			if runs and j == runs [-1][1] + 1:
				runs [-1][1] = j
			else:
				runs.append ([j, j])
		out.append ('%d lines differ: %s' % (len (set (bad)), ', '.join (
			str (s + 1) if s == e else '%d-%d' % (s + 1, e + 1) for s, e in runs [:12]
		) + (' ...' if len (runs) > 12 else '')))
	return out

def default_games ():
	games = []
	for d in sorted (glob.glob (os.path.join (HERE, '*', 'dev'))):
		g = os.path.dirname (d)
		if os.path.basename (g) not in SKIP:
			games.append (g)
	games += sorted (os.path.dirname (d) for d in glob.glob (os.path.join (HERE, 'ramiros', 'games', '*', 'dev')))
	return games

def main ():
	args = sys.argv [1:]
	engine = os.path.join (HERE, 'src')
	quiet = False
	games = []
	while args:
		a = args.pop (0)
		if a == '--engine':
			engine = args.pop (0)
		elif a == '--quiet':
			quiet = True
		elif a in ('-h', '--help'):
			print (__doc__ if __doc__ else open (__file__).read ().split ('\nimport') [0])
			return 0
		else:
			# A path, or a game's name in exp/ (uwol, ramiros/games/ramiro1)
			games.append (a if os.path.isdir (a) else os.path.join (HERE, a))
	games = games or default_games ()
	files = engine_files (engine)
	failed = 0
	for g in games:
		name = os.path.relpath (g, HERE) if g.startswith (HERE) else g
		results = [(f, check_file (os.path.join (engine, 'dev', f), os.path.join (g, 'dev', f))) for f in files]
		bad = [(f, r) for f, r in results if r]
		print ('%s: %s' % (name, 'OK' if not bad else '%d of %d files differ' % (len (bad), len (files))))
		if bad:
			failed += 1
			if not quiet:
				for f, r in bad:
					for m in r:
						print ('    %-26s %s' % (f, m))
	return 1 if failed else 0

if __name__ == '__main__':
	sys.exit (main ())
