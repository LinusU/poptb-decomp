# Minimal x86 disassembler covering the MSVC 4.2 /O2 integer subset.
# Produces (mnemonic, opstr) pairs in Intel syntax for scanner output.
import sys
sys.path.insert(0,'build')
from x86len import insn_length

REG8=['al','cl','dl','bl','ah','ch','dh','bh']
REG16=['ax','cx','dx','bx','sp','bp','si','di']
REG32=['eax','ecx','edx','ebx','esp','ebp','esi','edi']
SEG=['es','cs','ss','ds','fs','gs']

def sx(v,bits):
    if v>=(1<<(bits-1)): v-=(1<<bits)
    return v

def parse_modrm(b,i,wide):
    # returns (operand_text, reg_text, newi)
    modrm=b[i]; i+=1
    mod=modrm>>6; reg=(modrm>>3)&7; rm=modrm&7
    regt=(REG32 if wide else REG8)[reg]
    if mod==3:
        return (REG32 if wide else REG8)[rm],regt,i
    disp=0; base=None; index=None; scale=1; need_disp=0
    if rm==4:
        sib=b[i]; i+=1
        scale=1<<(sib>>6); index=(sib>>3)&7; base=sib&7
        if mod==0 and base==5: need_disp=4; base=None
    elif mod==0 and rm==5:
        need_disp=4
    if mod==1: need_disp=1
    elif mod==2: need_disp=4
    if need_disp==1:
        disp=sx(b[i],8); i+=1
    elif need_disp==4:
        disp=int.from_bytes(b[i:i+4],'little'); i+=4
        if disp>=0x80000000: disp-=0x100000000
    parts=[]
    if rm==4:
        elems=[]
        if base is not None: elems.append(REG32[base])
        if index!=5 or base is not None:
            if index!=5 or True:
                pass
        if index is not None and index!=4:
            idx=REG32[index]
            elems.append(f'{scale}*{idx}' if scale>1 else idx)
        txt='+'.join(elems)
    else:
        txt=REG32[rm]
    if need_disp==4 and mod==0 and ((rm==5) or (rm==4 and base is None)):
        txt=''
    if disp:
        if txt:
            txt+=('+' if disp>0 else '-')+hex(abs(disp))
        else:
            txt=hex(disp) if disp>=0 else '-'+hex(-disp)
    if not txt: txt='0x0'
    return '['+txt+']',regt,i

def disasm1(b,i):
    # returns (length, mnemonic, opstr)
    start=i
    opsize=32
    while b[i] in (0x66,0x67,0xf0,0xf2,0xf3,0x2e,0x36,0x3e,0x26,0x64,0x65):
        if b[i]==0x66: opsize=16
        i+=1
    op=b[i]; i+=1
    l=insn_length(b,start)
    total=start+l
    wide=opsize==32
    WT='dword' if wide else 'word'
    def hx(v): return hex(v)
    if 0xb0<=op<=0xbf:
        if op<0xb8:
            r=REG8[op-0xb0]
            imm=b[i]
        else:
            r=(REG32 if wide else REG16)[op-0xb8]
            nb=2 if opsize==16 else 4
            imm=int.from_bytes(b[i:i+nb],'little')
        return l,'mov',f'{r}, {hex(imm)}'
    if op in (0x50,0x51,0x52,0x53,0x54,0x55,0x56,0x57):
        return l,'push',REG32[op-0x50]
    if 0x58<=op<=0x5f:
        return l,'pop',REG32[op-0x58]
    if op==0x68:
        return l,'push',hex(int.from_bytes(b[i:i+4],'little'))
    if op==0x6a:
        return l,'push',hex(b[i])
    if op==0xc3: return l,'ret',''
    if op==0xc2: return l,'ret',hex(int.from_bytes(b[i:i+2],'little'))
    if op==0x99: return l,'cdq',''
    if op==0x98: return l,'cwde',''
    if op==0x90: return l,'nop',''
    if op==0xe8:
        rel=int.from_bytes(b[i:i+4],'little',signed=True)
        return l,'call',hex(rel)
    if op==0xe9:
        rel=int.from_bytes(b[i:i+4],'little',signed=True)
        return l,'jmp',hex(rel)
    if op==0xeb:
        return l,'jmp',hex(sx(b[i],8))
    if 0x70<=op<=0x7f:
        cc=['o','no','b','ae','e','ne','be','a','s','ns','p','np','l','ge','le','g'][op-0x70]
        return l,'j'+cc,hex(sx(b[i],8))
    if op==0x0f:
        op2=b[i+1]
        if 0x80<=op2<=0x8f:
            cc=['o','no','b','ae','e','ne','be','a','s','ns','p','np','l','ge','le','g'][op2-0x80]
            return l,'j'+cc,hex(int.from_bytes(b[i+2:i+6],'little',signed=True))
        if 0x90<=op2<=0x9f:
            cc=['o','no','b','ae','e','ne','be','a','s','ns','p','np','l','ge','le','g'][op2-0x90]
            rm,rt,j=parse_modrm(b,i+2,False)
            return l,'set'+cc,rm
        if op2 in (0xaf,):  # imul
            rm,rt,j=parse_modrm(b,i+2,wide)
            return l,'imul',f'{rt}, {rm}'
        if op2 in (0xb6,0xb7,0xbe,0xbf):
            m={0xb6:'movzx',0xb7:'movzx',0xbe:'movsx',0xbf:'movsx'}[op2]
            rm,rt,j=parse_modrm(b,i+2,op2 in (0xb7,0xbf))
            srcw='byte' if op2 in (0xb6,0xbe) else 'word'
            if rm.startswith('['): rm=srcw+' ptr '+rm
            return l,m,f'{rt}, {rm}'
        if op2 in (0xa3,0xab,0xb3,0xbb,0xba):
            rm,rt,j=parse_modrm(b,i+2,wide)
            return l,'bt',f'{rm}, {rt}'
        rm,rt,j=parse_modrm(b,i+2,wide)
        return l,f'0f{op2:02x}',f'{rt}, {rm}'
    # modrm-bearing groups
    G1={0x00:'add',0x01:'add',0x02:'add',0x03:'add',0x08:'or',0x09:'or',0x0a:'or',0x0b:'or',
        0x10:'adc',0x11:'adc',0x12:'adc',0x13:'adc',0x18:'sbb',0x19:'sbb',0x1a:'sbb',0x1b:'sbb',
        0x20:'and',0x21:'and',0x22:'and',0x23:'and',0x28:'sub',0x29:'sub',0x2a:'sub',0x2b:'sub',
        0x30:'xor',0x31:'xor',0x32:'xor',0x33:'xor',0x38:'cmp',0x39:'cmp',0x3a:'cmp',0x3b:'cmp',
        0x84:'test',0x85:'test',0x86:'xchg',0x87:'xchg',0x88:'mov',0x89:'mov',0x8a:'mov',0x8b:'mov',0x8d:'lea'}
    if op in G1:
        mn=G1[op]
        wideop=op&1 or op in (0x84,0x85) or (0x88<=op<=0x8b and op&1) or op==0x8d
        if op in (0x00,0x02,0x08,0x0a,0x10,0x12,0x18,0x1a,0x20,0x22,0x28,0x2a,0x30,0x32,0x38,0x3a,0x86,0x88,0x8a):
            wideop=False
        else:
            wideop=True if opsize==32 else 'w'
        rm,rt,j=parse_modrm(b,i,wideop!=False)
        wt='dword' if wideop==True else ('word' if wideop=='w' else 'byte')
        rmd=rm
        if rm.startswith('['): rmd=wt+' ptr '+rm
        direction=op&2
        if op in (0x84,0x85,0x86,0x87,0x88,0x89) or direction==0:
            return l,mn,f'{rmd}, {rt}'
        return l,mn,f'{rt}, {rmd}'
    if op in (0x80,0x81,0x83):
        rm,rt,j=parse_modrm(b,i,op!=0x80)
        reg=(b[i]>>3)&7
        mn=['add','or','adc','sbb','and','sub','xor','cmp'][reg]
        nb=1 if op in (0x80,0x83) else (2 if opsize==16 else 4)
        imm=int.from_bytes(b[j:j+nb],'little')
        if op==0x83: imm=sx(imm,8)&0xffffffff
        wt='byte' if op==0x80 else ('dword' if opsize==32 else 'word')
        rmd=(wt+' ptr '+rm) if rm.startswith('[') else rm
        return l,mn,f'{rmd}, {hex(imm)}'
    if op in (0xc6,0xc7):
        rm,rt,j=parse_modrm(b,i,op==0xc7)
        nb=1 if op==0xc6 else (2 if opsize==16 else 4)
        imm=int.from_bytes(b[j:j+nb],'little')
        wt='byte' if op==0xc6 else ('dword' if opsize==32 else 'word')
        rmd=(wt+' ptr '+rm) if rm.startswith('[') else rm
        return l,'mov',f'{rmd}, {hex(imm)}'
    if op in (0xc0,0xc1,0xd0,0xd1,0xd2,0xd3):
        rm,rt,j=parse_modrm(b,i,op in (0xc1,0xd1,0xd3))
        reg=(b[i]>>3)&7
        mn=['rol','ror','rcl','rcr','shl','shr','?','sar'][reg]
        if op in (0xc0,0xc1):
            amt=hex(b[j])
        elif op in (0xd0,0xd1): amt='1'
        else: amt='cl'
        wt='byte' if op in (0xc0,0xd0,0xd2) else ('dword' if opsize==32 else 'word')
        rmd=(wt+' ptr '+rm) if rm.startswith('[') else rm
        return l,mn,f'{rmd}, {amt}'
    if op in (0xf6,0xf7):
        rm,rt,j=parse_modrm(b,i,op==0xf7)
        reg=(b[i]>>3)&7
        mn=['test','test','not','neg','mul','imul','div','idiv'][reg]
        wt='byte' if op==0xf6 else ('dword' if opsize==32 else 'word')
        rmd=(wt+' ptr '+rm) if rm.startswith('[') else rm
        if reg in (0,1):
            nb=1 if op==0xf6 else (2 if opsize==16 else 4)
            imm=int.from_bytes(b[j:j+nb],'little')
            return l,'test',f'{rmd}, {hex(imm)}'
        return l,mn,rmd
    if op in (0xfe,0xff):
        rm,rt,j=parse_modrm(b,i,op==0xff)
        reg=(b[i]>>3)&7
        mn=['inc','dec','call','call','jmp','jmp','push','?'][reg]
        wt='byte' if op==0xfe else 'dword'
        rmd=(wt+' ptr '+rm) if rm.startswith('[') and mn in ('inc','dec','push') else rm
        return l,mn,rmd
    if op in (0x40,0x41,0x42,0x43,0x44,0x45,0x46,0x47):
        return l,'inc',REG32[op-0x40]
    if 0x48<=op<=0x4f:
        return l,'dec',REG32[op-0x48]
    if op in (0x69,0x6b):
        rm,rt,j=parse_modrm(b,i,True)
        nb=4 if op==0x69 else 1
        imm=int.from_bytes(b[j:j+nb],'little',signed=(op==0x6b))
        return l,'imul',f'{rt}, {rm}, {hex(imm)}'
    if op in (0xa0,0xa1,0xa2,0xa3):
        imm=int.from_bytes(b[i:i+4],'little')
        r=REG8[0] if op in (0xa0,0xa2) else REG32[0]
        wt='byte' if op in (0xa0,0xa2) else 'dword'
        if op in (0xa0,0xa1): return l,'mov',f'{r}, {wt} ptr [{hex(imm)}]'
        return l,'mov',f'{wt} ptr [{hex(imm)}], {r}'
    if op in (0x04,0x0c,0x14,0x1c,0x24,0x2c,0x34,0x3c):
        mn={0x04:'add',0x0c:'or',0x14:'adc',0x1c:'sbb',0x24:'and',0x2c:'sub',0x34:'xor',0x3c:'cmp'}[op]
        return l,mn,f'al, {hex(b[i])}'
    if op in (0x05,0x0d,0x15,0x1d,0x25,0x2d,0x35,0x3d):
        mn={0x05:'add',0x0d:'or',0x15:'adc',0x1d:'sbb',0x25:'and',0x2d:'sub',0x35:'xor',0x3d:'cmp'}[op]
        return l,mn,f'eax, {hex(int.from_bytes(b[i:i+4],"little"))}'
    if 0xd8<=op<=0xdf:
        rm,rt,j=parse_modrm(b,i,True)
        fm={0xd8:'fadd',0xd9:'fld',0xda:'fiadd',0xdb:'fild',0xdc:'fmul',0xdd:'fld',0xde:'fiadd',0xdf:'fild'}
        if b[i]>=0xc0:
            return l,'fx87',hex(op)+' '+hex(b[i])
        return l,fm.get(op,'fx87'),rm
    if op in (0xa4,0xa5): return l,'movs'+('b' if op==0xa4 else 'd'),''
    if op in (0xaa,0xab): return l,'stos'+('b' if op==0xaa else 'd'),''
    if op in (0xac,0xad): return l,'lods'+('b' if op==0xac else 'd'),''
    if op in (0xae,0xaf): return l,'scas'+('b' if op==0xae else 'd'),''
    if op==0xc9: return l,'leave',''
    if op==0x60: return l,'pushad',''
    if op==0x61: return l,'popad',''
    if op==0x9c: return l,'pushfd',''
    if op==0x9d: return l,'popfd',''
    if op in (0xe0,0xe1,0xe2): return l,'loop',hex(sx(b[i],8))
    if op==0xe3: return l,'jcxz',hex(sx(b[i],8))
    if op in (0xf8,): return l,'clc',''
    if op in (0xf9,): return l,'stc',''
    if op in (0xfc,): return l,'cld',''
    if op in (0xfd,): return l,'std',''
    if 0x91<=op<=0x97: return l,'xchg',f'eax, {REG32[op-0x90]}'
    if op==0x9b: return l,'wait',''
    return l,f'db{op:02x}',''

def disasm(b,base,n):
    out=[]
    i=0
    while i<n:
        l=insn_length(b,i)
        if l<1 or i+l>n: break
        l2,m,o=disasm1(b,i)
        out.append((base+i,m,o,b[i:i+l]))
        i+=l
    return out
