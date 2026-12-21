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
		"rect": [ 70.0, 50.0, 940.0, 680.0 ],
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
					"patching_rect": [ 24.0, 14.0, 260.0, 33.0 ],
					"text": "icst_lpc_analyze~"
				}
			},
			{
				"box": {
					"id": "obj-2",
					"linecount": 2,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 48.0, 890.0, 33.0 ],
					"text": "Source-Filter LPC Analyzer: extracts (1) unnormalized prediction residual (whitened excitation) and (2) spectral envelope model [gain, c0..c_{order-1}] in LSF or Lattice form.\nOptional args: order (even, default 16, [4..64]), framesize (default 1024, [128..8192]), hopsize (default 256, [32..framesize]). See icst_lpc_synth~.maxhelp for cross-synthesis & morphing."
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-3",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 94.0, 250.0, 20.0 ],
					"text": "1. Input Audio (click a clip to loop)"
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
					"patching_rect": [ 24.0, 120.0, 240.0, 92.0 ],
					"pitchcorrection": 0,
					"quality": "basic",
					"timestretch": [ 0 ]
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-5",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 300.0, 94.0, 420.0, 20.0 ],
					"text": "2. Analysis Parameters (order, framesize, hopsize, mode)"
				}
			},
			{
				"box": {
					"id": "obj-6",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 300.0, 118.0, 70.0, 22.0 ],
					"text": "loadmess 0"
				}
			},
			{
				"box": {
					"id": "obj-7",
					"maxclass": "live.tab",
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "", "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 300.0, 146.0, 180.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "lsf", "lattice" ],
							"parameter_initial": [ 0.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "LPC Mode",
							"parameter_mmax": 1,
							"parameter_shortname": "Mode",
							"parameter_type": 2,
							"parameter_unitstyle": 9
						}
					},
					"varname": "lpc_mode_tab"
				}
			},
			{
				"box": {
					"id": "obj-8",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 300.0, 178.0, 86.0, 22.0 ],
					"text": "prepend mode"
				}
			},
			{
				"box": {
					"id": "obj-30",
					"maxclass": "newobj",
					"numinlets": 3,
					"numoutlets": 3,
					"outlettype": [ "bang", "bang", "" ],
					"patching_rect": [ 398.0, 178.0, 56.0, 22.0 ],
					"text": "sel 0 1"
				}
			},
			{
				"box": {
					"id": "obj-31",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 398.0, 206.0, 108.0, 22.0 ],
					"text": "setminmax 0. 0.5"
				}
			},
			{
				"box": {
					"id": "obj-32",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 512.0, 206.0, 108.0, 22.0 ],
					"text": "setminmax -1. 1."
				}
			},
			{
				"box": {
					"id": "obj-33",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 500.0, 118.0, 74.0, 20.0 ],
					"text": "Order (even)"
				}
			},
			{
				"box": {
					"id": "obj-34",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 500.0, 144.0, 28.0, 22.0 ],
					"text": "8"
				}
			},
			{
				"box": {
					"id": "obj-35",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 532.0, 144.0, 28.0, 22.0 ],
					"text": "16"
				}
			},
			{
				"box": {
					"id": "obj-36",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 564.0, 144.0, 28.0, 22.0 ],
					"text": "24"
				}
			},
			{
				"box": {
					"id": "obj-37",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 500.0, 174.0, 86.0, 22.0 ],
					"text": "prepend order"
				}
			},
			{
				"box": {
					"id": "obj-38",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 592.0, 174.0, 78.0, 22.0 ],
					"text": "prepend size"
				}
			},
			{
				"box": {
					"id": "obj-39",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 620.0, 118.0, 130.0, 20.0 ],
					"text": "Framesize / Hopsize"
				}
			},
			{
				"box": {
					"id": "obj-40",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 620.0, 144.0, 146.0, 22.0 ],
					"text": "framesize 512, hopsize 128"
				}
			},
			{
				"box": {
					"id": "obj-41",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 772.0, 144.0, 152.0, 22.0 ],
					"text": "framesize 1024, hopsize 256"
				}
			},
			{
				"box": {
					"id": "obj-9",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 684.0, 176.0, 36.0, 22.0 ],
					"text": "clear"
				}
			},
			{
				"box": {
					"id": "obj-10",
					"maxclass": "toggle",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"parameter_enable": 0,
					"patching_rect": [ 730.0, 176.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-11",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 756.0, 178.0, 62.0, 20.0 ],
					"text": "@verbose"
				}
			},
			{
				"box": {
					"id": "obj-12",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 730.0, 206.0, 96.0, 22.0 ],
					"text": "prepend verbose"
				}
			},
			{
				"box": {
					"id": "obj-13",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 836.0, 176.0, 44.0, 22.0 ],
					"text": "status"
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"color": [ 0.4, 0.72, 1.0, 1.0 ],
					"fontface": 1,
					"fontsize": 13.0,
					"id": "obj-14",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "signal", "" ],
					"patching_rect": [ 24.0, 260.0, 210.0, 23.0 ],
					"text": "icst_lpc_analyze~ 16 1024 256"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-19",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 300.0, 250.0, 420.0, 20.0 ],
					"text": "3. Live Extracted Model Packet [gain, c0 .. c_{order-1}]"
				}
			},
			{
				"box": {
					"id": "obj-15",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"patching_rect": [ 300.0, 280.0, 58.0, 22.0 ],
					"text": "zl.slice 1"
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-16",
					"maxclass": "flonum",
					"numdecimalplaces": 4,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 300.0, 314.0, 68.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-17",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 300.0, 338.0, 96.0, 20.0 ],
					"text": "Residual RMS"
				}
			},
			{
				"box": {
					"candycane": 2,
					"id": "obj-18",
					"maxclass": "multislider",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"parameter_enable": 0,
					"patching_rect": [ 405.0, 280.0, 480.0, 128.0 ],
					"setminmax": [ 0.0, 0.5 ],
					"setstyle": 1,
					"size": 16
				}
			},
			{
				"box": {
					"id": "obj-20",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 300.0, 414.0, 610.0, 20.0 ],
					"text": "LSF plots an ascending staircase in (0, 0.5) fs (close pairs = formants); Lattice plots reflection coeffs in (-1, 1)."
				}
			},
			{
				"box": {
					"id": "obj-21",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 24.0, 392.0, 195.0, 22.0 ],
					"text": "icst_lpc_synth~ 16 @usegain 0"
				}
			},
			{
				"box": {
					"id": "obj-22",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 418.0, 260.0, 20.0 ],
					"text": "Minimal round-trip verifier (@usegain 0)"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-23",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 300.0, 456.0, 480.0, 20.0 ],
					"text": "4. Monitor Selector (compare Original, Raw Residual, and Round-Trip)"
				}
			},
			{
				"box": {
					"id": "obj-24",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 300.0, 480.0, 70.0, 22.0 ],
					"text": "loadmess 0"
				}
			},
			{
				"box": {
					"id": "obj-25",
					"maxclass": "live.tab",
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "", "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 300.0, 508.0, 520.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "1. Round-Trip Resynthesis", "2. Original Input", "3. Raw Residual (whitened source)" ],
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
					"id": "obj-26",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 300.0, 540.0, 29.5, 22.0 ],
					"text": "+ 1"
				}
			},
			{
				"box": {
					"id": "obj-27",
					"maxclass": "newobj",
					"numinlets": 4,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 24.0, 540.0, 240.0, 22.0 ],
					"text": "selector~ 3 1"
				}
			},
			{
				"box": {
					"id": "obj-28",
					"lastchannelcount": 0,
					"maxclass": "live.gain~",
					"numinlets": 2,
					"numoutlets": 5,
					"orientation": 1,
					"outlettype": [ "signal", "signal", "", "float", "list" ],
					"parameter_enable": 1,
					"patching_rect": [ 24.0, 596.0, 150.0, 47.0 ],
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
					"id": "obj-29",
					"maxclass": "ezdac~",
					"numinlets": 2,
					"numoutlets": 0,
					"patching_rect": [ 200.0, 596.0, 45.0, 45.0 ]
				}
			}
		],
		"lines": [
			{
				"patchline": {
					"destination": [ "obj-14", 0 ],
					"source": [ "obj-4", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-27", 2 ],
					"source": [ "obj-4", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-7", 0 ],
					"source": [ "obj-6", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-8", 0 ],
					"source": [ "obj-7", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-30", 0 ],
					"source": [ "obj-7", 0 ]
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
					"destination": [ "obj-32", 0 ],
					"source": [ "obj-30", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-18", 0 ],
					"source": [ "obj-31", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-18", 0 ],
					"source": [ "obj-32", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-14", 0 ],
					"source": [ "obj-8", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-21", 0 ],
					"source": [ "obj-8", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-37", 0 ],
					"source": [ "obj-34", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-38", 0 ],
					"source": [ "obj-34", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-37", 0 ],
					"source": [ "obj-35", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-38", 0 ],
					"source": [ "obj-35", 0 ]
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
					"source": [ "obj-36", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-14", 0 ],
					"source": [ "obj-37", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-21", 0 ],
					"source": [ "obj-37", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-18", 0 ],
					"source": [ "obj-38", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-14", 0 ],
					"source": [ "obj-40", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-14", 0 ],
					"source": [ "obj-41", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-14", 0 ],
					"source": [ "obj-9", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-12", 0 ],
					"source": [ "obj-10", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-14", 0 ],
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
					"destination": [ "obj-21", 0 ],
					"source": [ "obj-14", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-27", 3 ],
					"source": [ "obj-14", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-21", 1 ],
					"source": [ "obj-14", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-15", 0 ],
					"source": [ "obj-14", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-16", 0 ],
					"source": [ "obj-15", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-18", 0 ],
					"source": [ "obj-15", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-27", 1 ],
					"source": [ "obj-21", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-25", 0 ],
					"source": [ "obj-24", 0 ]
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
					"destination": [ "obj-27", 0 ],
					"source": [ "obj-26", 0 ]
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
					"destination": [ "obj-28", 1 ],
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
					"destination": [ "obj-29", 1 ],
					"source": [ "obj-28", 1 ]
				}
			}
		],
		"autosave": 0
	}
}
