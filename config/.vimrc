" ~/.vimrc — Competitive Programming C++ (macOS + Ubuntu)

" Basic setup
set nocompatible
filetype plugin indent on
syntax on


" General editing
set autoindent
set autoread
set backspace=indent,eol,start
set belloff=all
set cino+=L0
set completeopt=menuone,noinsert,noselect
set expandtab
set hidden
set hlsearch
set ignorecase
set incsearch
set mouse=a
set nobackup
set nocompatible
set noerrorbells
set noswapfile
set nowritebackup
set number
set pastetoggle=<F2>
set relativenumber
set ruler
set scrolloff=999
set shiftwidth=4
set shortmess+=c
set showcmd
set smartcase
set smartindent
set softtabstop=4
set splitbelow
set splitright
set tabstop=4
set timeoutlen=300
set ttimeoutlen=10
set t_vb=
set undodir=~/.vim/undo//
set undofile
set updatetime=300
set visualbell
set wildmenu
set wildmode=longest:full,full

" Cross-platform clipboard
if has('mac')
    set clipboard=unnamed
else
    set clipboard=unnamedplus
endif


" Create undo directory if missing
if !isdirectory($HOME.'/.vim/undo')
    call mkdir($HOME.'/.vim/undo', 'p')
endif


" Netrw improvements
let g:netrw_keepdir = 0
let g:netrw_localrmdir = 'rm -r'


" Keybindings
"   General
    inoremap {<CR> {<CR>}<Esc>O
    inoremap {} {}
    inoremap jk <Esc>
    nnoremap <Tab> %
"   Undo and Redo
    nnoremap <C-z> u
    inoremap <C-z> <C-o>u
    vnoremap <C-z> <Esc>u
"   Save File
    nnoremap <C-s> :update<CR>
    inoremap <C-s> <Esc>:update<CR>gi
    vnoremap <C-s> <Esc>:update<CR>
"   Select All
    nnoremap <C-a> ggVG
    inoremap <C-a> <Esc>ggVG
    vnoremap <C-a> <Esc>ggVG
"   Copy (Yank) Selection to System Clipboard
    vnoremap <C-c> "+y
    nnoremap <C-c> "+yy
"   Cut (Delete) Selection to System Clipboard
    vnoremap <C-x> "+d
    nnoremap <C-x> "+dd


" Leader mappings
    let mapleader = "\<Space>"
"   Save current file
    nnoremap <Leader>w :write<CR>
"   Quick comment
    nnoremap <Leader>/ 0i//<ESC>
"   Select all
    nnoremap <Leader>a ggVG
"   Open netrw
    nnoremap <Leader>e :e .<CR>
"   Vertical split
    nnoremap <Leader>n :vs<CR>
"   Jump list
    nnoremap <Leader>o <C-O>
    nnoremap <Leader>i <C-I>
"   First non-blank
    nnoremap <Leader>b ^
"   Reload vimrc
    nnoremap <Leader>s :source ~/.vimrc<CR>
"   Clear console
    nnoremap <Leader>c :silent !clear<CR>:redraw!<CR>
"   Pasate yanked text into ~/in
    nnoremap <Leader>p :call writefile(split(substitute(getreg('+'), "\r", '', 'g'), "\n"), expand('~/in')) \| echom "~\/in updated"<CR>
"   Reset ~/in to a single line containing 0
    nnoremap <Leader>r :call writefile(['0'], expand('~/in')) \| echom "~\/in reset to 0"<CR>
"   Add a test case to ~/in
    function! s:CPNextTest() abort
      let l:path  = expand('~/in')
      " Read existing lines (if any), stripping any stray CRs from the file itself
      let l:lines = filereadable(l:path)
            \ ? map(readfile(l:path), 'substitute(v:val, "\r", "", "g")')
            \ : []
      " Current counter (0 if file is empty/missing or first line isn't a number)
      let l:n    = empty(l:lines) ? 0 : str2nr(l:lines[0])
      let l:rest = empty(l:lines) ? [] : l:lines[1:]
      " Clipboard contents, CR-stripped and split into lines
      let l:clip = split(substitute(getreg('+'), "\r", '', 'g'), "\n")
      " split() leaves one trailing '' when the clipboard ends with a newline; drop it
      " (only one, so intentional blank lines inside/at the end are preserved)
      if !empty(l:clip) && l:clip[-1] ==# ''
        call remove(l:clip, -1)
      endif
      call writefile([string(l:n + 1)] + l:rest + l:clip, l:path)
      echom printf('~/in: case %d, +%d line(s)', l:n + 1, len(l:clip))
    endfunction
    nnoremap <Leader>t :call <SID>CPNextTest()<CR>


" Comands
"   Debug build
    command! Gdb !g++ -std=c++23 -O0 -g -o %< % && ./%<


" Autocmd
"   Append template to new C++ files
    autocmd BufNewFile *.cpp if expand('%:t') !~# '_\(int\|gen\)\.cpp$' | 
        \ 0r ~/cp/library/templates/problem.cpp | 
        \ if get(g:, 'test_cases', 0) | 34delete | 31,32delete | endif | 
        \ execute "normal! 23Gi\<Tab>" | 
        \ startinsert! | 
        \ endif
"   Append template to new interactor files
    autocmd BufNewFile *_int.cpp 0r ~/cp/library/templates/interactor.cpp | 
        \ execute "normal! 28Gi\<Tab>" | 
        \ startinsert!
"   Append template to new generator files
    autocmd BufNewFile *_gen.cpp 0r ~/cp/library/templates/generator.cpp | 
        \ execute "normal! 29Gi\<Tab>" | 
        \ startinsert!
"   Append template to new library headers
    autocmd BufNewFile *.h 0r ~/cp/library/templates/library.h | 
        \ execute "normal! 9G" | 
        \ startinsert!
"   C++ compile & run (using your build.sh workflow)
    autocmd FileType cpp setlocal makeprg=g++\ -std=c++23\ -O2\ -Wall\ -Wextra\ -o\ %:r\ %
    function! BuildCpp(flags, run) abort
        if !filereadable(expand('%')) || &modified
            write
        endif
        let l:src = shellescape(expand('%:r'))   " filename without extension
        let l:bin = shellescape(expand('%:t:r')) " basename without extension
        let l:cmd = '!build.sh ' . l:src . ' ' . a:flags
        if a:run
            let l:cmd .= ' && ./' . l:bin . ' < ~/in'
        endif
        execute l:cmd
    endfunction
    autocmd FileType cpp nnoremap <buffer> <F10> <Cmd>call BuildCpp('--verbose --debug', 1)<CR>
    autocmd FileType cpp inoremap <buffer> <F10> <Cmd>call BuildCpp('--verbose --debug', 1)<CR>
    autocmd FileType cpp vnoremap <buffer> <F10> <Cmd>call BuildCpp('--verbose --debug', 1)<CR>
    autocmd FileType cpp nnoremap <buffer> <F9>  <Cmd>call BuildCpp('--debug', 1)<CR>
    autocmd FileType cpp inoremap <buffer> <F9>  <Cmd>call BuildCpp('--debug', 1)<CR>
    autocmd FileType cpp vnoremap <buffer> <F9>  <Cmd>call BuildCpp('--debug', 1)<CR>
    autocmd FileType cpp nnoremap <buffer> <F8>  <Cmd>call BuildCpp('', 0)<CR>
    autocmd FileType cpp inoremap <buffer> <F8>  <Cmd>call BuildCpp('', 0)<CR>
    autocmd FileType cpp vnoremap <buffer> <F8>  <Cmd>call BuildCpp('', 0)<CR>
"   Stress tests
    function! RunStress(compile) abort
        update
        let n = input('tests: ', '100')
        if n !~# '^\d\+$' | let n = '100' | endif

        let base = split(expand('%:t:r'), '_')[0]
        let dir  = expand('%:p:h')
        let generator = dir . '/' . base . '_gen.cpp'
        let interactor = dir . '/' . base . '_int.cpp'
        let cmd = '!cd ' . shellescape(dir)

        if filereadable(generator)
            if a:compile
                let cmd .= ' && build.sh --verbose ' . shellescape(base)
                      \ . ' && build.sh ' . shellescape(base . '_slow')
                      \ . ' && build.sh --verbose --debug ' . shellescape(base . '_gen')
            endif
            let cmd .= ' && stress.sh ' . shellescape(base) . ' '
                  \ . shellescape(base . '_slow') . ' '
                  \ . shellescape(base . '_gen') . ' ' . n
        elseif filereadable(interactor)
            if a:compile
                let cmd .= ' && build.sh --verbose ' . shellescape(base)
                      \ . ' && build.sh --verbose --debug ' . shellescape(base . '_int')
            endif
            let cmd .= ' && interact.sh ' . shellescape(base) . ' '
                  \ . shellescape(base . '_int') . ' ' . n
        else
            echoerr 'No _gen.cpp or _int.cpp file found for ' . base
            return
        endif

        execute cmd
    endfunction
    autocmd FileType cpp nnoremap <buffer> <F7>  <Cmd>call RunStress(0)<CR>
    autocmd FileType cpp inoremap <buffer> <F7>  <Cmd>call RunStress(0)<CR>
    autocmd FileType cpp vnoremap <buffer> <F7>  <Cmd>call RunStress(0)<CR>
    autocmd FileType cpp nnoremap <buffer> <F6>  <Cmd>call RunStress(1)<CR>
    autocmd FileType cpp inoremap <buffer> <F6>  <Cmd>call RunStress(1)<CR>
    autocmd FileType cpp vnoremap <buffer> <F6>  <Cmd>call RunStress(1)<CR>
"   Compile inline local includes to *_compiled.cpp
    function! CPInline()
        write
        let src = expand('%:p')
        let out = fnamemodify(src, ':r') . '_compiled.cpp'
        let err = system('compile.sh ' . shellescape(src))
        if v:shell_error
            echohl ErrorMsg | echomsg substitute(err, '\n', ' ', 'g') | echohl None
            return
        endif
        let @+ = join(readfile(out), "\n")
        if !has('clipboard')
            call system('xclip -selection clipboard < ' . shellescape(out))
        endif
        execute 'botright vsplit ' . fnameescape(out)
        echomsg 'Copied ' . fnamemodify(out, ':t')
    endfunction
    autocmd FileType cpp nnoremap <silent> <buffer> <F4> <Cmd>call CPInline()<CR>
    autocmd FileType cpp inoremap <silent> <buffer> <F4> <Cmd>call CPInline()<CR>
    autocmd FileType cpp vnoremap <silent> <buffer> <F4> <Cmd>call CPInline()<CR>


" Plugin management (vim-plug only)
call plug#begin('~/.vim/plugged')
Plug 'bfrg/vim-c-cpp-modern'
Plug 'tpope/vim-commentary'
Plug 'tpope/vim-surround'
Plug 'tpope/vim-repeat'
Plug 'junegunn/fzf', { 'do': { -> fzf#install() } }
Plug 'junegunn/fzf.vim'
Plug 'sirver/ultisnips'
    let g:UltiSnipsExpandTrigger = '<tab>'
    let g:UltiSnipsJumpForwardTrigger = '<tab>'
    let g:UltiSnipsJumpBackwardTrigger = '<s-tab>'
call plug#end()
