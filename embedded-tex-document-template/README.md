# Embedding a Standalone TeX Subfile into a Top Level TeX File
Each TeX file can only have a single document environment usually. To import standalone external TeX files into a single top level TeX file, the imported file must have its document environment tags (\begin{document} ... 
\end{document}) removed along with packages that are redundant due to being included in the top level TeX file already. 

## Using the **```subfiles```** Package
To embed sub TeX files without making any of these deletions, or any deletions at all rather, the **subfiles** package can be used as such:

A top level TeX file must use the **subfiles** package in the preamble. a sub TeX file can be included using the **\subfile{...}** command as shown below.

```
% This is the top level TeX file

\documentclass{article}

\usepackage{subfiles}

\begin{document}

% Top file text can be written here...

% The .tex file extension can be ommitted here
\subfile{relative_path_to_subfile_dir/subfile_name} 

% Top file text can also be written here

\end{document}
```

To prepare the sub TeX file to be included into the top level file, the **subfiles** type of **documentclass** must be used. The code block below presents this use case.

```
% The .tex file extension can be ommitted here
\documentclass[relative_path_to_top_level_dir/top_level_file_name]{subfiles}  

\begin{document}

% Sub file text can be written here...

\end{document}
```

Including TeX subfiles using the **subfiles** package seamlessly integrates standalone renderable TeX files into the top level TeX file. The inclusion of sub files' sections and subsections into the top level file is rendered and ordered as if the contents inside of the sub file document environements were to be directy copied and pasted into the top level without using the **subfiles** package. 

For more info, this directory contains a top level and sub level file pair as an example for including sub level files into a top level one.  