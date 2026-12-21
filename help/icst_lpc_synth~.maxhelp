{
	"patcher": {
		"fileversion": 1,
		"appversion": {
			"major": 9,
			"minor": 0,
			"revision": 0,
			"architecture": "arm64",
			"modernui": 1
		},
		"classnamespace": "box",
		"rect": [ 40.0, 35.0, 1100.0, 840.0 ],
		"bglocked": 0,
		"openinpresentation": 0,
		"default_fontsize": 12.0,
		"default_fontface": 0,
		"default_fontname": "Arial",
		"gridonopen": 1,
		"gridsize": [ 15.0, 15.0 ],
		"gridsnaponopen": 1,
		"objectsnaponopen": 1,
		"statusbarvisible": 2,
		"toolbarvisible": 1,
		"boxes": [
			{
				"box": {
					"fontface": 1,
					"fontsize": 24.0,
					"id": "obj-1",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 14.0, 240.0, 33.0 ],
					"text": "icst_lpc_synth~"
				}
			},
			{
				"box": {
					"id": "obj-2",
					"linecount": 2,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 48.0, 1050.0, 33.0 ],
					"text": "Source-Filter LPC Resynthesizer: shapes ANY excitation (Residual = round-trip, Saw~ = vocoder, Noise~ = whisper) with a gliding LSF or Lattice spectral envelope.\nOptional arg: order (even, default 16, [4..64]). Attributes: order, mode (lsf/lattice), freeze, usegain (0=Residual 1:1, 1=Saw~/Noise~ envelope), verbose. Message: clear, status."
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-3",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 94.0, 260.0, 20.0 ],
					"text": "1. Target Voice / Envelope Source"
				}
			},
			{
				"box": {
					"basictuning": 440,
					"clipheight": 28.0,
					"data": {
						"clips": [
							{
								"absolutepath": "cherokee.aif",
								"filename": "cherokee.aif",
								"filekind": "audiofile",
								"id": "u00000001",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "anton.aif",
								"filename": "anton.aif",
								"filekind": "audiofile",
								"id": "u00000002",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "drumLoop.aif",
								"filename": "drumLoop.aif",
								"filekind": "audiofile",
								"id": "u00000003",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							}
						]
					},
					"followglobaltempo": 0,
					"formantcorrection": 0,
					"id": "obj-4",
					"maxclass": "playlist~",
					"mode": "basic",
					"numinlets": 1,
					"numoutlets": 5,
					"originallength": [ 0.0, "ticks" ],
					"originaltempo": 120.0,
					"outlettype": [ "signal", "signal", "signal", "", "dictionary" ],
					"parameter_enable": 0,
					"patching_rect": [ 24.0, 120.0, 230.0, 92.0 ],
					"pitchcorrection": 0,
					"quality": "basic",
					"timestretch": [ 0 ]
				}
			},
			{
				"box": {
					"id": "obj-5",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "signal", "" ],
					"patching_rect": [ 24.0, 224.0, 180.0, 22.0 ],
					"text": "icst_lpc_analyze~ 16 1024 256"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-6",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 286.0, 94.0, 460.0, 20.0 ],
					"text": "2. Filter Mode (LSF vs. Lattice) & Live vs. Snapshot Morph (A <-> B)"
				}
			},
			{
				"box": {
					"id": "obj-7",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 286.0, 118.0, 70.0, 22.0 ],
					"text": "loadmess 0"
				}
			},
			{
				"box": {
					"id": "obj-8",
					"maxclass": "live.tab",
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "", "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 286.0, 146.0, 350.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "1. Live Analysis (follows clip)", "2. Snapshot Morph (A <-> B)" ],
							"parameter_initial": [ 0.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Envelope Mode",
							"parameter_mmax": 1,
							"parameter_shortname": "Env Mode",
							"parameter_type": 2,
							"parameter_unitstyle": 9
						}
					},
					"varname": "env_mode_tab"
				}
			},
			{
				"box": {
					"id": "obj-36",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 655.0, 118.0, 70.0, 22.0 ],
					"text": "loadmess 0"
				}
			},
			{
				"box": {
					"id": "obj-37",
					"maxclass": "live.tab",
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "", "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 655.0, 146.0, 175.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "lsf", "lattice" ],
							"parameter_initial": [ 0.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Filter Mode",
							"parameter_mmax": 1,
							"parameter_shortname": "Mode",
							"parameter_type": 2,
							"parameter_unitstyle": 9
						}
					},
					"varname": "synth_mode_tab"
				}
			},
			{
				"box": {
					"id": "obj-38",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 844.0, 146.0, 86.0, 22.0 ],
					"text": "prepend mode"
				}
			},
			{
				"box": {
					"id": "obj-73",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "bang", "int" ],
					"patching_rect": [ 655.0, 176.0, 40.0, 22.0 ],
					"text": "t b i"
				}
			},
			{
				"box": {
					"id": "obj-74",
					"maxclass": "newobj",
					"numinlets": 3,
					"numoutlets": 3,
					"outlettype": [ "bang", "bang", "" ],
					"patching_rect": [ 705.0, 176.0, 56.0, 22.0 ],
					"text": "sel 0 1"
				}
			},
			{
				"box": {
					"id": "obj-75",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 775.0, 176.0, 108.0, 22.0 ],
					"text": "setminmax 0. 0.5"
				}
			},
			{
				"box": {
					"id": "obj-76",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 890.0, 176.0, 108.0, 22.0 ],
					"text": "setminmax -1. 1."
				}
			},
			{
				"box": {
					"id": "obj-53",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "int", "int", "int" ],
					"patching_rect": [ 286.0, 178.0, 76.0, 22.0 ],
					"text": "t i i i"
				}
			},
			{
				"box": {
					"id": "obj-9",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 286.0, 206.0, 34.0, 22.0 ],
					"text": "== 0"
				}
			},
			{
				"box": {
					"id": "obj-10",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 286.0, 234.0, 54.0, 22.0 ],
					"text": "gate 1 1"
				}
			},
			{
				"box": {
					"id": "obj-54",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "bang", "" ],
					"patching_rect": [ 342.0, 206.0, 40.0, 22.0 ],
					"text": "sel 1"
				}
			},
			{
				"box": {
					"id": "obj-55",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 380.0, 420.0, 54.0, 22.0 ],
					"text": "gate 1 0"
				}
			},
			{
				"box": {
					"id": "obj-11",
					"maxclass": "button",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 396.0, 196.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-12",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 422.0, 198.0, 72.0, 20.0 ],
					"text": "Capture A"
				}
			},
			{
				"box": {
					"id": "obj-13",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"patching_rect": [ 396.0, 226.0, 42.0, 22.0 ],
					"text": "zl.reg"
				}
			},
			{
				"box": {
					"id": "obj-14",
					"maxclass": "button",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 502.0, 196.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-15",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 528.0, 198.0, 72.0, 20.0 ],
					"text": "Capture B"
				}
			},
			{
				"box": {
					"id": "obj-16",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"patching_rect": [ 502.0, 226.0, 42.0, 22.0 ],
					"text": "zl.reg"
				}
			},
			{
				"box": {
					"id": "obj-18",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 620.0, 206.0, 450.0, 22.0 ],
					"text": "0.018 0.015 0.0227 0.0509 0.0699 0.1261 0.1663 0.1971 0.2284 0.2608 0.2893 0.3197 0.3497 0.3826 0.41 0.4417 0.4703"
				}
			},
			{
				"box": {
					"id": "obj-19",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 620.0, 232.0, 450.0, 22.0 ],
					"text": "0.012 0.0067 0.0252 0.0559 0.0672 0.1202 0.1639 0.196 0.227 0.2601 0.2885 0.3193 0.3491 0.3823 0.4097 0.4416 0.4702"
				}
			},
			{
				"box": {
					"id": "obj-71",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 620.0, 258.0, 450.0, 22.0 ],
					"text": "0.018 -0.9836 0.0593 0.4128 0.3682 0.2695 0.0969 -0.0489 -0.0896 -0.0864 -0.0541 0.0537 0.1197 0.1257 0.129 0.0558 0.0668"
				}
			},
			{
				"box": {
					"id": "obj-72",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 620.0, 284.0, 450.0, 22.0 ],
					"text": "0.012 -0.9932 0.0054 0.3514 0.2692 0.1102 -0.0893 -0.1927 -0.1678 -0.1026 -0.0229 0.1002 0.1542 0.1395 0.1257 0.0476 0.0685"
				}
			},
			{
				"box": {
					"id": "obj-20",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 380.0, 266.0, 62.0, 48.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ 0.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Morph A <-> B",
							"parameter_mmax": 1.0,
							"parameter_mmin": 0.0,
							"parameter_shortname": "Morph",
							"parameter_type": 0,
							"parameter_unitstyle": 1
						}
					},
					"varname": "morph_dial"
				}
			},
			{
				"box": {
					"id": "obj-21",
					"linecount": 3,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 450.0, 312.0, 560.0, 47.0 ],
					"text": "How to Morph: 1) Play voice -> click Capture A on one vowel, Capture B on another;\n2) Switch to '2. Snapshot Morph' and drag Morph dial (use Saw~ or Noise~ excitation).\n(Auto-loads matching /a/ and /i/ presets when switching between LSF and Lattice modes.)"
				}
			},
			{
				"box": {
					"id": "obj-22",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "bang", "bang", "float" ],
					"patching_rect": [ 380.0, 326.0, 60.0, 22.0 ],
					"text": "t b b f"
				}
			},
			{
				"box": {
					"id": "obj-23",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"patching_rect": [ 380.0, 360.0, 42.0, 22.0 ],
					"text": "zl.reg"
				}
			},
			{
				"box": {
					"id": "obj-24",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"patching_rect": [ 440.0, 360.0, 42.0, 22.0 ],
					"text": "zl.reg"
				}
			},
			{
				"box": {
					"id": "obj-25",
					"maxclass": "newobj",
					"numinlets": 3,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 380.0, 390.0, 280.0, 22.0 ],
					"text": "vexpr ($f1 * (1. - $f3)) + ($f2 * $f3) @scalarmode 1"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-26",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 274.0, 310.0, 20.0 ],
					"text": "3. Excitation Signal & Pitch (Fixed or Tracked)"
				}
			},
			{
				"box": {
					"id": "obj-27",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 24.0, 298.0, 70.0, 22.0 ],
					"text": "loadmess 0"
				}
			},
			{
				"box": {
					"id": "obj-28",
					"maxclass": "live.tab",
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "", "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 24.0, 326.0, 330.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "1. Residual (Round-trip)", "2. Saw~ (Vocoder)", "3. Noise~ (Whisper)" ],
							"parameter_initial": [ 0.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Excitation",
							"parameter_mmax": 2,
							"parameter_shortname": "Excitation",
							"parameter_type": 2,
							"parameter_unitstyle": 9
						}
					},
					"varname": "exc_tab"
				}
			},
			{
				"box": {
					"id": "obj-29",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 24.0, 358.0, 29.5, 22.0 ],
					"text": "+ 1"
				}
			},
			{
				"box": {
					"id": "obj-30",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 90.0, 358.0, 56.0, 48.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ 110.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Saw Pitch (Hz)",
							"parameter_mmax": 440.0,
							"parameter_mmin": 55.0,
							"parameter_shortname": "Saw Hz",
							"parameter_type": 0,
							"parameter_unitstyle": 3
						}
					},
					"varname": "saw_pitch_dial"
				}
			},
			{
				"box": {
					"id": "obj-56",
					"maxclass": "toggle",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"parameter_enable": 0,
					"patching_rect": [ 156.0, 358.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-57",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 182.0, 360.0, 150.0, 20.0 ],
					"text": "Follow Pitch (icst_f0~)"
				}
			},
			{
				"box": {
					"id": "obj-58",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"patching_rect": [ 880.0, 370.0, 110.0, 22.0 ],
					"text": "icst_f0~ 1024 256"
				}
			},
			{
				"box": {
					"id": "obj-59",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 880.0, 400.0, 112.0, 22.0 ],
					"text": "if $f1 > 40. then $f1"
				}
			},
			{
				"box": {
					"id": "obj-60",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 156.0, 386.0, 54.0, 22.0 ],
					"text": "gate 1 0"
				}
			},
			{
				"box": {
					"id": "obj-31",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 90.0, 416.0, 62.0, 22.0 ],
					"text": "saw~ 110."
				}
			},
			{
				"box": {
					"id": "obj-32",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 90.0, 444.0, 42.0, 22.0 ],
					"text": "*~ 0.7"
				}
			},
			{
				"box": {
					"id": "obj-33",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 230.0, 416.0, 46.0, 22.0 ],
					"text": "noise~"
				}
			},
			{
				"box": {
					"id": "obj-34",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 230.0, 444.0, 42.0, 22.0 ],
					"text": "*~ 0.7"
				}
			},
			{
				"box": {
					"id": "obj-35",
					"maxclass": "newobj",
					"numinlets": 4,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 24.0, 484.0, 250.0, 22.0 ],
					"text": "selector~ 3 1"
				}
			},
			{
				"box": {
					"id": "obj-67",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 290.0, 456.0, 32.0, 22.0 ],
					"text": "> 0"
				}
			},
			{
				"box": {
					"id": "obj-68",
					"maxclass": "toggle",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"parameter_enable": 0,
					"patching_rect": [ 328.0, 456.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-69",
					"linecount": 2,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 290.0, 484.0, 86.0, 33.0 ],
					"text": "@usegain\n0=Res, 1=Ext"
				}
			},
			{
				"box": {
					"id": "obj-70",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 290.0, 556.0, 96.0, 22.0 ],
					"text": "prepend usegain"
				}
			},
			{
				"box": {
					"id": "obj-39",
					"maxclass": "toggle",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"parameter_enable": 0,
					"patching_rect": [ 24.0, 526.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-40",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 52.0, 528.0, 62.0, 20.0 ],
					"text": "@freeze"
				}
			},
			{
				"box": {
					"id": "obj-41",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 24.0, 556.0, 88.0, 22.0 ],
					"text": "prepend freeze"
				}
			},
			{
				"box": {
					"id": "obj-42",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 124.0, 526.0, 36.0, 22.0 ],
					"text": "clear"
				}
			},
			{
				"box": {
					"id": "obj-43",
					"maxclass": "toggle",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"parameter_enable": 0,
					"patching_rect": [ 170.0, 526.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-44",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 196.0, 528.0, 62.0, 20.0 ],
					"text": "@verbose"
				}
			},
			{
				"box": {
					"id": "obj-45",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 170.0, 556.0, 96.0, 22.0 ],
					"text": "prepend verbose"
				}
			},
			{
				"box": {
					"id": "obj-46",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 272.0, 526.0, 44.0, 22.0 ],
					"text": "status"
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"color": [ 0.4, 0.72, 1.0, 1.0 ],
					"fontface": 1,
					"fontsize": 13.0,
					"id": "obj-47",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 24.0, 608.0, 175.0, 23.0 ],
					"text": "icst_lpc_synth~ 16"
				}
			},
			{
				"box": {
					"id": "obj-48",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"patching_rect": [ 395.0, 456.0, 58.0, 22.0 ],
					"text": "zl.slice 1"
				}
			},
			{
				"box": {
					"candycane": 2,
					"id": "obj-49",
					"maxclass": "multislider",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"parameter_enable": 0,
					"patching_rect": [ 395.0, 486.0, 480.0, 120.0 ],
					"setminmax": [ 0.0, 0.5 ],
					"setstyle": 1,
					"size": 16
				}
			},
			{
				"box": {
					"id": "obj-50",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 395.0, 610.0, 620.0, 20.0 ],
					"text": "LSF plots an ascending staircase in (0, 0.5) fs (close pairs = formants); Lattice plots reflection coeffs in (-1, 1)."
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-61",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 395.0, 646.0, 460.0, 20.0 ],
					"text": "4. Monitor Selector (Resynthesized vs. Original vs. Raw Residual)"
				}
			},
			{
				"box": {
					"id": "obj-62",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 395.0, 670.0, 70.0, 22.0 ],
					"text": "loadmess 0"
				}
			},
			{
				"box": {
					"id": "obj-63",
					"maxclass": "live.tab",
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "", "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 395.0, 696.0, 490.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "1. Resynthesized Output", "2. Original Input", "3. Raw Residual (before synth)" ],
							"parameter_initial": [ 0.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Monitor",
							"parameter_mmax": 2,
							"parameter_shortname": "Monitor",
							"parameter_type": 2,
							"parameter_unitstyle": 9
						}
					},
					"varname": "monitor_tab"
				}
			},
			{
				"box": {
					"id": "obj-64",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 395.0, 726.0, 29.5, 22.0 ],
					"text": "+ 1"
				}
			},
			{
				"box": {
					"id": "obj-66",
					"maxclass": "newobj",
					"numinlets": 4,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 24.0, 696.0, 260.0, 22.0 ],
					"text": "selector~ 3 1"
				}
			},
			{
				"box": {
					"id": "obj-51",
					"lastchannelcount": 0,
					"maxclass": "live.gain~",
					"numinlets": 2,
					"numoutlets": 5,
					"orientation": 1,
					"outlettype": [ "signal", "signal", "", "float", "list" ],
					"parameter_enable": 1,
					"patching_rect": [ 24.0, 750.0, 150.0, 47.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ -6.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "live.gain~",
							"parameter_mmax": 6.0,
							"parameter_mmin": -70.0,
							"parameter_shortname": "Output",
							"parameter_type": 0,
							"parameter_unitstyle": 4
						}
					},
					"varname": "live.gain~"
				}
			},
			{
				"box": {
					"id": "obj-52",
					"maxclass": "ezdac~",
					"numinlets": 2,
					"numoutlets": 0,
					"patching_rect": [ 200.0, 750.0, 45.0, 45.0 ]
				}
			}
		],
		"lines": [
			{
				"patchline": {
					"destination": [ "obj-5", 0 ],
					"source": [ "obj-4", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-58", 0 ],
					"source": [ "obj-4", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-66", 2 ],
					"source": [ "obj-4", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-35", 1 ],
					"source": [ "obj-5", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-66", 3 ],
					"source": [ "obj-5", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-10", 1 ],
					"source": [ "obj-5", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-13", 1 ],
					"source": [ "obj-5", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-16", 1 ],
					"source": [ "obj-5", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-8", 0 ],
					"source": [ "obj-7", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-53", 0 ],
					"source": [ "obj-8", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-54", 0 ],
					"source": [ "obj-53", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-55", 0 ],
					"source": [ "obj-53", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-9", 0 ],
					"source": [ "obj-53", 2 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-10", 0 ],
					"source": [ "obj-9", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-54", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-47", 1 ],
					"source": [ "obj-10", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-48", 0 ],
					"source": [ "obj-10", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-13", 0 ],
					"source": [ "obj-11", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-23", 1 ],
					"source": [ "obj-13", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-16", 0 ],
					"source": [ "obj-14", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-24", 1 ],
					"source": [ "obj-16", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-37", 0 ],
					"source": [ "obj-36", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-38", 0 ],
					"source": [ "obj-37", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-73", 0 ],
					"source": [ "obj-37", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-73", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-74", 0 ],
					"source": [ "obj-73", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-18", 0 ],
					"source": [ "obj-74", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-19", 0 ],
					"source": [ "obj-74", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-75", 0 ],
					"source": [ "obj-74", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-71", 0 ],
					"source": [ "obj-74", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-72", 0 ],
					"source": [ "obj-74", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-76", 0 ],
					"source": [ "obj-74", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-49", 0 ],
					"source": [ "obj-75", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-49", 0 ],
					"source": [ "obj-76", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-23", 1 ],
					"source": [ "obj-18", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-24", 1 ],
					"source": [ "obj-19", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-23", 1 ],
					"source": [ "obj-71", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-24", 1 ],
					"source": [ "obj-72", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-5", 0 ],
					"source": [ "obj-38", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-47", 0 ],
					"source": [ "obj-38", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-22", 0 ],
					"source": [ "obj-20", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-25", 2 ],
					"source": [ "obj-22", 2 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-24", 0 ],
					"source": [ "obj-22", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-23", 0 ],
					"source": [ "obj-22", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-25", 1 ],
					"source": [ "obj-24", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-25", 0 ],
					"source": [ "obj-23", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-55", 1 ],
					"source": [ "obj-25", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-47", 1 ],
					"source": [ "obj-55", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-48", 0 ],
					"source": [ "obj-55", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-49", 0 ],
					"source": [ "obj-48", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-28", 0 ],
					"source": [ "obj-27", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-29", 0 ],
					"source": [ "obj-28", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-67", 0 ],
					"source": [ "obj-28", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-68", 0 ],
					"source": [ "obj-67", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-70", 0 ],
					"source": [ "obj-68", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-47", 0 ],
					"source": [ "obj-70", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-35", 0 ],
					"source": [ "obj-29", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-31", 0 ],
					"source": [ "obj-30", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-59", 0 ],
					"source": [ "obj-58", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-60", 1 ],
					"source": [ "obj-59", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-60", 0 ],
					"source": [ "obj-56", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-31", 0 ],
					"source": [ "obj-60", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-32", 0 ],
					"source": [ "obj-31", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-35", 2 ],
					"source": [ "obj-32", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-34", 0 ],
					"source": [ "obj-33", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-35", 3 ],
					"source": [ "obj-34", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-47", 0 ],
					"source": [ "obj-35", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-41", 0 ],
					"source": [ "obj-39", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-47", 0 ],
					"source": [ "obj-41", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-47", 0 ],
					"source": [ "obj-42", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-45", 0 ],
					"source": [ "obj-43", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-47", 0 ],
					"source": [ "obj-45", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-47", 0 ],
					"source": [ "obj-46", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-66", 1 ],
					"source": [ "obj-47", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-63", 0 ],
					"source": [ "obj-62", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-64", 0 ],
					"source": [ "obj-63", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-66", 0 ],
					"source": [ "obj-64", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-51", 0 ],
					"source": [ "obj-66", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-51", 1 ],
					"source": [ "obj-66", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-52", 0 ],
					"source": [ "obj-51", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-52", 1 ],
					"source": [ "obj-51", 1 ]
				}
			}
		],
		"autosave": 0
	}
}
