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
		"rect": [ 80.0, 80.0, 960.0, 780.0 ],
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
					"patching_rect": [ 24.0, 16.0, 220.0, 33.0 ],
					"text": "icst_vdelay~"
				}
			},
			{
				"box": {
					"id": "obj-2",
					"linecount": 2,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 52.0, 880.0, 33.0 ],
					"text": "Time-varying fractional delay line using 1st-order allpass interpolation (ICST DSP Library, icstdsp::VarDelay).\nOptional creation arg: maxdelay in ms (default 1000.0, range [1.0, 60000.0]). Supports control-rate block gliding and audio-rate modulation."
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-3",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 98.0, 260.0, 20.0 ],
					"text": "1. Audio Source (playlist~ or built-in synth)"
				}
			},
			{
				"box": {
					"id": "obj-4",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 122.0, 250.0, 20.0 ],
					"text": "Click a clip below to play/loop stock audio:"
				}
			},
			{
				"box": {
					"basictuning": 440,
					"clipheight": 28.0,
					"data": {
						"clips": [
							{
								"absolutepath": "drumLoop.aif",
								"filename": "drumLoop.aif",
								"filekind": "audiofile",
								"id": "u00000001",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "jongly.aif",
								"filename": "jongly.aif",
								"filekind": "audiofile",
								"id": "u00000002",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "cherokee.aif",
								"filename": "cherokee.aif",
								"filekind": "audiofile",
								"id": "u00000003",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "anton.aif",
								"filename": "anton.aif",
								"filekind": "audiofile",
								"id": "u00000004",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							}
						]
					},
					"followglobaltempo": 0,
					"formantcorrection": 0,
					"id": "obj-5",
					"maxclass": "playlist~",
					"mode": "basic",
					"numinlets": 1,
					"numoutlets": 5,
					"originallength": [ 0.0, "ticks" ],
					"originaltempo": 120.0,
					"outlettype": [ "signal", "signal", "signal", "", "dictionary" ],
					"parameter_enable": 0,
					"patching_rect": [ 24.0, 145.0, 260.0, 118.0 ],
					"pitchcorrection": 0,
					"quality": "basic",
					"timestretch": [ 0 ]
				}
			},
			{
				"box": {
					"id": "obj-6",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 340.0, 98.0, 70.0, 22.0 ],
					"text": "loadmess 1"
				}
			},
			{
				"box": {
					"id": "obj-7",
					"maxclass": "toggle",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"parameter_enable": 0,
					"patching_rect": [ 340.0, 126.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-8",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 368.0, 128.0, 140.0, 20.0 ],
					"text": "Percussive synth toggle"
				}
			},
			{
				"box": {
					"id": "obj-9",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "bang" ],
					"patching_rect": [ 340.0, 156.0, 63.0, 22.0 ],
					"text": "metro 250"
				}
			},
			{
				"box": {
					"id": "obj-10",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 340.0, 184.0, 66.0, 22.0 ],
					"text": "random 12"
				}
			},
			{
				"box": {
					"id": "obj-11",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 340.0, 210.0, 32.0, 22.0 ],
					"text": "+ 48"
				}
			},
			{
				"box": {
					"id": "obj-12",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 340.0, 236.0, 32.0, 22.0 ],
					"text": "mtof"
				}
			},
			{
				"box": {
					"id": "obj-13",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "bang", "float" ],
					"patching_rect": [ 340.0, 262.0, 31.0, 22.0 ],
					"text": "t b f"
				}
			},
			{
				"box": {
					"id": "obj-14",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 400.0, 262.0, 72.0, 22.0 ],
					"text": "1. 2 0. 180"
				}
			},
			{
				"box": {
					"id": "obj-15",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 340.0, 294.0, 43.0, 22.0 ],
					"text": "cycle~"
				}
			},
			{
				"box": {
					"id": "obj-16",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "signal", "bang" ],
					"patching_rect": [ 400.0, 294.0, 34.0, 22.0 ],
					"text": "line~"
				}
			},
			{
				"box": {
					"id": "obj-17",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 340.0, 326.0, 79.0, 22.0 ],
					"text": "*~"
				}
			},
			{
				"box": {
					"id": "obj-18",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 24.0, 282.0, 70.0, 22.0 ],
					"text": "loadmess 0"
				}
			},
			{
				"box": {
					"id": "obj-19",
					"items": [ "Stock Clips (playlist~)", "Built-in Percussive Synth" ],
					"maxclass": "umenu",
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "int", "", "" ],
					"parameter_enable": 0,
					"patching_rect": [ 24.0, 310.0, 175.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-20",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 24.0, 338.0, 29.5, 22.0 ],
					"text": "+ 1"
				}
			},
			{
				"box": {
					"id": "obj-21",
					"maxclass": "newobj",
					"numinlets": 3,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 24.0, 372.0, 160.0, 22.0 ],
					"text": "selector~ 2 1"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-22",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 520.0, 98.0, 390.0, 20.0 ],
					"text": "2. Modulation Mode (Control-Rate Glide vs. Audio-Rate LFO)"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-23",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 520.0, 124.0, 210.0, 20.0 ],
					"text": "Path A: Control-Rate Block Glide"
				}
			},
			{
				"box": {
					"id": "obj-24",
					"linecount": 2,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 520.0, 146.0, 195.0, 33.0 ],
					"text": "Sweep dial fast: VarDelay glides\nsmoothly per block (no zipper noise)."
				}
			},
			{
				"box": {
					"id": "obj-25",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 520.0, 184.0, 56.0, 48.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ 10.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Delay (ms)",
							"parameter_mmax": 500.0,
							"parameter_mmin": 0.0,
							"parameter_shortname": "Delay",
							"parameter_type": 0,
							"parameter_unitstyle": 2
						}
					},
					"varname": "live.dial"
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-26",
					"maxclass": "flonum",
					"maximum": 1000.0,
					"minimum": 0.0,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 520.0, 240.0, 62.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-27",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 586.0, 241.0, 68.0, 20.0 ],
					"text": "Delay (ms)"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-28",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 735.0, 124.0, 195.0, 20.0 ],
					"text": "Path B: Audio-Rate LFO"
				}
			},
			{
				"box": {
					"id": "obj-29",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 735.0, 148.0, 60.0, 22.0 ],
					"text": "0.5 5. 7."
				}
			},
			{
				"box": {
					"id": "obj-30",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 800.0, 149.0, 140.0, 20.0 ],
					"text": "Chorus (2..12 ms)"
				}
			},
			{
				"box": {
					"id": "obj-31",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 735.0, 174.0, 75.0, 22.0 ],
					"text": "0.25 2.25 2.75"
				}
			},
			{
				"box": {
					"id": "obj-32",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 814.0, 175.0, 130.0, 20.0 ],
					"text": "Flanger (0.5..5 ms)"
				}
			},
			{
				"box": {
					"id": "obj-33",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 820.0, 118.0, 88.0, 22.0 ],
					"text": "loadmess bang"
				}
			},
			{
				"box": {
					"id": "obj-34",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "float", "float", "float" ],
					"patching_rect": [ 735.0, 204.0, 140.0, 22.0 ],
					"text": "unpack 0. 0. 0."
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-35",
					"maxclass": "flonum",
					"minimum": 0.0,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 735.0, 234.0, 50.0, 22.0 ]
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-36",
					"maxclass": "flonum",
					"minimum": 0.0,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 796.0, 234.0, 50.0, 22.0 ]
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-37",
					"maxclass": "flonum",
					"minimum": 0.0,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 856.0, 234.0, 50.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-38",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 735.0, 258.0, 178.0, 20.0 ],
					"text": "Rate(Hz)  Depth(ms)  Ctr(ms)"
				}
			},
			{
				"box": {
					"id": "obj-39",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 735.0, 286.0, 56.0, 22.0 ],
					"text": "cycle~ 0.5"
				}
			},
			{
				"box": {
					"id": "obj-40",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 735.0, 316.0, 80.0, 22.0 ],
					"text": "*~ 5."
				}
			},
			{
				"box": {
					"id": "obj-41",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 735.0, 346.0, 140.0, 22.0 ],
					"text": "+~ 7."
				}
			},
			{
				"box": {
					"id": "obj-42",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 230.0, 310.0, 36.0, 22.0 ],
					"text": "clear"
				}
			},
			{
				"box": {
					"id": "obj-43",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 270.0, 311.0, 100.0, 20.0 ],
					"text": "Zero delay buffer"
				}
			},
			{
				"box": {
					"id": "obj-44",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 230.0, 340.0, 82.0, 22.0 ],
					"text": "loadmess 1000"
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-45",
					"maxclass": "flonum",
					"maximum": 60000.0,
					"minimum": 1.0,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 230.0, 370.0, 62.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-46",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 296.0, 371.0, 150.0, 20.0 ],
					"text": "maxdelay [1..60000 ms]"
				}
			},
			{
				"box": {
					"id": "obj-47",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 230.0, 400.0, 106.0, 22.0 ],
					"text": "prepend maxdelay"
				}
			},
			{
				"box": {
					"id": "obj-48",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 440.0, 444.0, 110.0, 22.0 ],
					"text": "icst_vdelay~ 1000"
				}
			},
			{
				"box": {
					"id": "obj-49",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 645.0, 444.0, 110.0, 22.0 ],
					"text": "icst_vdelay~ 1000"
				}
			},
			{
				"box": {
					"id": "obj-50",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 210.0, 444.0, 70.0, 22.0 ],
					"text": "loadmess 0"
				}
			},
			{
				"box": {
					"id": "obj-51",
					"items": [ "Control-Rate Glide (Manual ms)", "Audio-Rate LFO (Chorus/Flanger)" ],
					"maxclass": "umenu",
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "int", "", "" ],
					"parameter_enable": 0,
					"patching_rect": [ 210.0, 474.0, 210.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-52",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 210.0, 504.0, 29.5, 22.0 ],
					"text": "+ 1"
				}
			},
			{
				"box": {
					"id": "obj-53",
					"maxclass": "newobj",
					"numinlets": 3,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 210.0, 536.0, 454.0, 22.0 ],
					"text": "selector~ 2 1"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-54",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 400.0, 574.0, 210.0, 20.0 ],
					"text": "3. Dry/Wet Mix & Output"
				}
			},
			{
				"box": {
					"id": "obj-55",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 400.0, 598.0, 78.0, 22.0 ],
					"text": "loadmess 0.5"
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-56",
					"maxclass": "flonum",
					"maximum": 1.0,
					"minimum": 0.0,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 400.0, 626.0, 52.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-57",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 456.0, 627.0, 340.0, 20.0 ],
					"text": "Dry/Wet: 0.0 = dry, 0.5 = chorus/flanger, 1.0 = vibrato/pitch-shift"
				}
			},
			{
				"box": {
					"id": "obj-58",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 400.0, 654.0, 63.0, 22.0 ],
					"text": "pack 0. 15."
				}
			},
			{
				"box": {
					"id": "obj-59",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "signal", "bang" ],
					"patching_rect": [ 400.0, 682.0, 55.0, 22.0 ],
					"text": "line~ 0.5"
				}
			},
			{
				"box": {
					"id": "obj-60",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 24.0, 682.0, 42.0, 22.0 ],
					"text": "*~"
				}
			},
			{
				"box": {
					"id": "obj-61",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 210.0, 682.0, 42.0, 22.0 ],
					"text": "*~"
				}
			},
			{
				"box": {
					"id": "obj-62",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 330.0, 682.0, 42.0, 22.0 ],
					"text": "!-~ 1."
				}
			},
			{
				"box": {
					"id": "obj-63",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 110.0, 720.0, 42.0, 22.0 ],
					"text": "+~"
				}
			},
			{
				"box": {
					"id": "obj-64",
					"lastchannelcount": 0,
					"maxclass": "live.gain~",
					"numinlets": 2,
					"numoutlets": 5,
					"orientation": 1,
					"outlettype": [ "signal", "signal", "", "float", "list" ],
					"parameter_enable": 1,
					"patching_rect": [ 110.0, 750.0, 140.0, 47.0 ],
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
					"id": "obj-65",
					"maxclass": "ezdac~",
					"numinlets": 2,
					"numoutlets": 0,
					"patching_rect": [ 275.0, 748.0, 45.0, 45.0 ]
				}
			}
		],
		"lines": [
			{
				"patchline": {
					"destination": [ "obj-7", 0 ],
					"source": [ "obj-6", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-9", 0 ],
					"source": [ "obj-7", 0 ]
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
					"destination": [ "obj-11", 0 ],
					"source": [ "obj-10", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-12", 0 ],
					"source": [ "obj-11", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-13", 0 ],
					"source": [ "obj-12", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-14", 0 ],
					"source": [ "obj-13", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-15", 0 ],
					"source": [ "obj-13", 1 ]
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
					"destination": [ "obj-17", 0 ],
					"source": [ "obj-15", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-17", 1 ],
					"source": [ "obj-16", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-21", 1 ],
					"source": [ "obj-5", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-21", 2 ],
					"source": [ "obj-17", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-19", 0 ],
					"source": [ "obj-18", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-19", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-21", 0 ],
					"source": [ "obj-20", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-48", 0 ],
					"source": [ "obj-21", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-49", 0 ],
					"source": [ "obj-21", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-60", 0 ],
					"source": [ "obj-21", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-26", 0 ],
					"source": [ "obj-25", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-48", 1 ],
					"source": [ "obj-26", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-34", 0 ],
					"source": [ "obj-29", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-34", 0 ],
					"source": [ "obj-31", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-29", 0 ],
					"source": [ "obj-33", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-35", 0 ],
					"source": [ "obj-34", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-36", 0 ],
					"source": [ "obj-34", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-37", 0 ],
					"source": [ "obj-34", 2 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-39", 0 ],
					"source": [ "obj-35", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-40", 1 ],
					"source": [ "obj-36", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-41", 1 ],
					"source": [ "obj-37", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-40", 0 ],
					"source": [ "obj-39", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-41", 0 ],
					"source": [ "obj-40", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-49", 1 ],
					"source": [ "obj-41", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-48", 0 ],
					"source": [ "obj-42", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-49", 0 ],
					"source": [ "obj-42", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-45", 0 ],
					"source": [ "obj-44", 0 ]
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
					"destination": [ "obj-48", 0 ],
					"source": [ "obj-47", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-49", 0 ],
					"source": [ "obj-47", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-53", 1 ],
					"source": [ "obj-48", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-53", 2 ],
					"source": [ "obj-49", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-51", 0 ],
					"source": [ "obj-50", 0 ]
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
					"destination": [ "obj-53", 0 ],
					"source": [ "obj-52", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-61", 0 ],
					"source": [ "obj-53", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-56", 0 ],
					"source": [ "obj-55", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-58", 0 ],
					"source": [ "obj-56", 0 ]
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
					"destination": [ "obj-61", 1 ],
					"source": [ "obj-59", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-62", 0 ],
					"source": [ "obj-59", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-60", 1 ],
					"source": [ "obj-62", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-63", 0 ],
					"source": [ "obj-60", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-63", 1 ],
					"source": [ "obj-61", 0 ]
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
					"destination": [ "obj-64", 1 ],
					"source": [ "obj-63", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-65", 0 ],
					"source": [ "obj-64", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-65", 1 ],
					"source": [ "obj-64", 1 ]
				}
			}
		],
		"autosave": 0
	}
}
