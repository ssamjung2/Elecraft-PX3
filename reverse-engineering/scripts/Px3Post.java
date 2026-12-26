/*
 * PX3 firmware reverse-engineering: Ghidra analysis script.
 * Copyright (C) 2026 KW9D <https://github.com/ssamjung2>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * This program is free software: you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the Free
 * Software Foundation, either version 3 of the License, or (at your option)
 * any later version. See the LICENSE file in this directory for the full text.
 */

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.io.*;import java.util.*;
public class Px3Post extends GhidraScript{
 public void run() throws Exception{
  PrintWriter f=new PrintWriter("/home/claude/px3/funcs.tsv"),l=new PrintWriter("/home/claude/px3/listing.txt"),c=new PrintWriter("/home/claude/px3/decomp.c");
  // sweep: functions starting with LNK not yet covered
  AddressSpace s=currentProgram.getAddressFactory().getDefaultAddressSpace();
  int add=0;
  for(long pc=0x210;pc<0x2cda8;pc+=2){Address a=s.getAddress(pc*2);int v=currentProgram.getMemory().getInt(a);
   if((v&0xffc000)==0xfa0000&&(v&1)==0&&getInstructionContaining(a)==null){if(disassemble(a)){createFunction(a,null);add++;}}}
  analyzeChanges(currentProgram);
  println("lnk sweep added "+add);
  DecompInterface d=new DecompInterface();d.openProgram(currentProgram);int n=0,bad=0;long cov=0;
  for(Function x:currentProgram.getFunctionManager().getFunctions(true)){n++;
   StringBuilder cs=new StringBuilder();for(Function y:x.getCalledFunctions(monitor))cs.append(y.getEntryPoint()).append(' ');
   int cr=x.getCallingFunctions(monitor).size();cov+=x.getBody().getNumAddresses();
   f.println(x.getEntryPoint()+"\t"+x.getName()+"\t"+x.getBody().getNumAddresses()+"\t"+cr+"\t"+cs);
   DecompileResults r=d.decompileFunction(x,20,monitor);
   if(r.getDecompiledFunction()!=null)c.println("// @"+x.getEntryPoint()+"\n"+r.getDecompiledFunction().getC());else bad++;}
  for(Instruction i:currentProgram.getListing().getInstructions(true))l.println(i.getAddress()+"\t"+i);
  f.close();l.close();c.close();println("functions "+n+" decompile-failed "+bad+" bytes "+cov);
 }}
