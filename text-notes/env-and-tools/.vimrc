call plug#begin('~/.vim/plugged')

Plug 'Yggdroot/indentLine'
Plug 'preservim/nerdtree'
Plug 'tomasiser/vim-code-dark'
Plug 'octol/vim-cpp-enhanced-highlight'

call plug#end()

set tabstop=4		" set tab 4
set shiftwidth=4	" set tab 4
set expandtab	" convert tab to space
set guifont=JetBrains\ Mono\ Regular:h16
set encoding=utf-8
set number
set cursorline
set signcolumn=yes

" status line
set laststatus=2    " always display status line
set statusline= 	" clean default setting
set noshowmode

function! StatuslineActive()

let g:currentmode={
       \ 'n'  : 'NORMAL',
       \ 'v'  : 'VISUAL',
       \ 'V'  : 'V-Line',
       \ "\<C-V>" : 'V-Block',
       \ 'i'  : 'INSERT',
       \ 'R'  : 'Replace',
       \ 'Rv' : 'V-Replace',
       \ 'c'  : 'Command',
       \ 't' : 'TERMINAL',
       \}

  "let l:current_mode = mode()
  let l:current_mode = ' ['.'%{toupper(g:currentmode[mode()])}'.'] '
  " if we want to add 'm' items in our statusline
  let l:cursor_position = ' Ln %l,Col %c '
  let l:indentation = ' %{(&expandtab=="1") ? "Spaces: ".&tabstop : "Tab Size: ".&tabstop}'
  let l:encoding = ' %{&fenc} '
  let l:end_of_line_sequence = ' %{(&fileformat=="dos")? "CRLF" : "LF"} '
  let l:percent = ' %p%% '
  let l:language_mode = ' %{&filetype} '
  " the `.` is basically to ignore whitespace before and put it right after the previous component
  let l:statusline_left = l:current_mode
  let l:statusline_middle = ''
  let l:statusline_right = l:cursor_position.l:indentation.l:encoding.l:end_of_line_sequence.l:percent.l:language_mode
  return l:statusline_left.'%='.l:statusline_middle.'%='.l:statusline_right
endfunction

" component for inactive window
function! StatuslineInactive()
  " the component goes here
endfunction

" load statusline using `autocmd` event with this function
function! StatuslineLoad(mode)
  if a:mode ==# 'active'
    " to make it simple, %! is to evaluate the current changes in the window
    " it can be useful for evaluate current mode in statusline. For more info:
    " :help statusline.
    setlocal statusline=%!StatuslineActive()
  else
    setlocal statusline=%!StatuslineInactive()
  endif
endfunction

" so that autocmd didn't stack up and slow down vim
augroup statusline_startup
  autocmd!
  " for more info :help WinEnter and :help BufWinEnter
  autocmd WinEnter,BufWinEnter * call StatuslineLoad('active')
  autocmd WinLeave * call StatuslineLoad('inactive')
augroup END


syntax on
set ruler

" map
inoremap jk <esc>
noremap <F3> :NERDTreeToggle<CR>
noremap <F3> :NERDTreeToggle<CR>

" set indent-line
let g:indentLine_enabled=1
let g:indentLine_char='┊'
let g:indentLine_conceallevel=2

" ========== color themt and highlight ==========
set termguicolors 

" set cpp-enhanced-highlight
let g:cpp_class_decl_highlight=1
let g:cpp_class_scope_highlight=1
let g:cpp_member_variable_highlight=1
let g:cpp_posix_standard=1
let g:cpp_concepts_highlight=1
let g:cpp_experimental_simple_template_highlight=1

colorscheme codedark
let g:codedark_modern=1
" set class/structure color
"highlight! link cppStructure #4EC9B0
highlight cppClassName ctermfg=44 guifg=#4EC9B0


" transparent background
highlight Normal guibg=NONE ctermbg=NONE
highlight NonText guibg=NONE ctermbg=NONE
highlight Folded guibg=NONE ctermbg=NONE
highlight StatusLine guibg=NONE ctermbg=NONE
highlight LineNr guibg=NONE ctermbg=NONE
highlight SignColumn guibg=NONE ctermbg=NONE 
highlight CursorLine ctermbg=black




